#include <ArduinoBLE.h>
#include <Arduino_BMI270_BMM150.h>
#include <Chirale_TensorFlowLite.h>
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "model.h"

const int BOUTON = 7;
const char* SERVICE_UUID = "19B10000-E8F2-537E-4F6C-D104768A1214";
const char* CHAR_UUID    = "19B10001-E8F2-537E-4F6C-D104768A1214";
const byte CMD_OUVRIR = 1;
const byte CMD_FERMER = 2;

const int FREQ_MS = 10;
const int LONGUEUR = 200;
const float ECHELLE_ACC = 4.0;
const float ECHELLE_GYR = 2000.0;
const float SEUIL = 0.80;
const int MIN_MESURES = 20;

const char* NOMS[] = {"autre", "cercle", "croix"};
const int NB_CLASSES = 3;

constexpr int TAILLE_ARENA = 60 * 1024;
alignas(16) uint8_t arena[TAILLE_ARENA];

tflite::MicroMutableOpResolver<12> resolver;
const tflite::Model* tfModel;
tflite::MicroInterpreter* interpreter;
TfLiteTensor* entree;
TfLiteTensor* sortie;

int nouvelles = 0;
unsigned long dureeReelle = 0;

int enregistrerGeste() {
  for (int i = 0; i < LONGUEUR * 6; i++) entree->data.f[i] = 0;

  int n = 0;
  nouvelles = 0;
  float ax = 0, ay = 0, az = 0, gx = 0, gy = 0, gz = 0;
  unsigned long debut = millis();
  unsigned long dernier = debut;

  while (digitalRead(BOUTON) == LOW) {
    if (millis() - dernier < FREQ_MS) continue;
    dernier += FREQ_MS;

    if (IMU.accelerationAvailable()) { IMU.readAcceleration(ax, ay, az); nouvelles++; }
    if (IMU.gyroscopeAvailable())    IMU.readGyroscope(gx, gy, gz);

    if (n < LONGUEUR) {
      float* p = &entree->data.f[n * 6];
      p[0] = ax / ECHELLE_ACC; p[1] = ay / ECHELLE_ACC; p[2] = az / ECHELLE_ACC;
      p[3] = gx / ECHELLE_GYR; p[4] = gy / ECHELLE_GYR; p[5] = gz / ECHELLE_GYR;
      n++;
    }
  }
  dureeReelle = millis() - debut;
  return n;
}

int classifier() {
  if (interpreter->Invoke() != kTfLiteOk) {
    Serial.println("Erreur Invoke");
    return 0;
  }
  int meilleur = 0;
  for (int i = 0; i < NB_CLASSES; i++) {
    float v = sortie->data.f[i];
    Serial.print("  "); Serial.print(NOMS[i]); Serial.print(" : ");
    Serial.println(v, 3);
    if (v > sortie->data.f[meilleur]) meilleur = i;
  }
  if (sortie->data.f[meilleur] < SEUIL) return 0;
  return meilleur;
}


bool envoyerCommande(byte cmd) {
  if (!BLE.begin()) { Serial.println("Erreur démarrage BLE"); return false; }

  bool ok = false;
  Serial.println("Recherche du coffre...");
  BLE.scanForUuid(SERVICE_UUID);

  BLEDevice coffre;
  unsigned long debut = millis();
  while (millis() - debut < 5000) {
    coffre = BLE.available();
    if (coffre) break;
  }
  BLE.stopScan();

  if (!coffre) {
    Serial.println("Coffre introuvable");
  } else if (!coffre.connect()) {
    Serial.println("Échec de connexion");
  } else if (!coffre.discoverAttributes()) {
    Serial.println("Échec discoverAttributes");
    coffre.disconnect();
  } else {
    BLECharacteristic commande = coffre.characteristic(CHAR_UUID);
    if (!commande || !commande.canWrite()) {
      Serial.println("Caractéristique introuvable");
    } else {
      commande.writeValue(cmd);
      delay(100);
      Serial.println("Commande envoyée");
      ok = true;
    }
    coffre.disconnect();
  }

  BLE.end();
  return ok;
}

void setup() {
  Serial.begin(115200);
  unsigned long t = millis();
  while (!Serial && millis() - t < 3000);

  pinMode(BOUTON, INPUT_PULLUP);

  if (!IMU.begin()) { Serial.println("Erreur IMU"); while (true); }

  resolver.AddConv2D();
  resolver.AddMaxPool2D();
  resolver.AddFullyConnected();
  resolver.AddReshape();
  resolver.AddSoftmax();
  resolver.AddExpandDims();
  resolver.AddSqueeze();
  resolver.AddShape();
  resolver.AddStridedSlice();
  resolver.AddPack();
  resolver.AddRelu();

  tfModel = tflite::GetModel(model);
  static tflite::MicroInterpreter interp(tfModel, resolver, arena, TAILLE_ARENA);
  interpreter = &interp;

  if (interpreter->AllocateTensors() != kTfLiteOk) {
    Serial.println("Erreur AllocateTensors");
    while (true);
  }
  entree = interpreter->input(0);
  sortie = interpreter->output(0);

  Serial.println("PRET : maintiens le bouton, fais le geste, relâche.");
}

void loop() {
  if (digitalRead(BOUTON) != LOW) return;

  Serial.println("Écoute du geste...");
  int n = enregistrerGeste();
  Serial.print("Geste de "); Serial.print(n); Serial.print(" mesures en ");
  Serial.print(dureeReelle); Serial.print(" ms (");
  Serial.print(nouvelles); Serial.println(" nouvelles)");

  if (n < MIN_MESURES) {
    Serial.println(">>> Appui trop court, ignoré\n");
    delay(200);
    return;
  }

  int classe = classifier();

  if (strcmp(NOMS[classe], "cercle") == 0) {
    Serial.println(">>> CERCLE reconnu : envoi OUVERTURE");
    envoyerCommande(CMD_OUVRIR);
  } else if (strcmp(NOMS[classe], "croix") == 0) {
    Serial.println(">>> CROIX reconnue : envoi FERMETURE");
    envoyerCommande(CMD_FERMER);
  } else {
    Serial.println(">>> Geste refusé (autre ou confiance insuffisante)");
  }
  Serial.println();
  delay(200);
}