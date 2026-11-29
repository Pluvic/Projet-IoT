#include <ArduinoBLE.h>
#include <Stepper.h>

Stepper monMoteur(2048, 8, 10, 9, 11);  // ordre IN1, IN3, IN2, IN4
const int LED = 2;
const int PAS_OUVERTURE = 512;

const byte CMD_OUVRIR = 1;
const byte CMD_FERMER = 2;

BLEService coffreService("19B10000-E8F2-537E-4F6C-D104768A1214");
BLEByteCharacteristic commandeChar("19B10001-E8F2-537E-4F6C-D104768A1214",
                                   BLERead | BLEWrite);

bool ouvert = false;

void relacherMoteur() {
  for (int pin = 8; pin <= 11; pin++) digitalWrite(pin, LOW);
}

void ouvrir() {
  if (ouvert) { Serial.println("Déjà ouvert, ignoré"); return; }
  Serial.println("Ouverture");
  digitalWrite(LED, HIGH);
  monMoteur.step(-PAS_OUVERTURE);
  relacherMoteur();
  ouvert = true;
}

void fermer() {
  if (!ouvert) { Serial.println("Déjà fermé, ignoré"); return; }
  Serial.println("Fermeture");
  digitalWrite(LED, LOW);
  monMoteur.step(PAS_OUVERTURE);
  relacherMoteur();
  ouvert = false;
}

void setup() {
  pinMode(LED, OUTPUT);
  monMoteur.setSpeed(10);

  Serial.begin(9600);

  if (!BLE.begin()) {
    Serial.println("Erreur démarrage BLE");
    while (true);
  }

  BLE.setLocalName("Coffre");
  BLE.setAdvertisedService(coffreService);
  coffreService.addCharacteristic(commandeChar);
  BLE.addService(coffreService);
  commandeChar.writeValue(0);

  BLE.advertise();
  Serial.println("Coffre en attente de la télécommande...");
}

void loop() {
  BLE.poll();

  if (commandeChar.written()) {
    byte cmd = commandeChar.value();
    if (cmd == CMD_OUVRIR)      ouvrir();
    else if (cmd == CMD_FERMER) fermer();
  }
}