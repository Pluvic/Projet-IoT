#include <ArduinoBLE.h>

const int BOUTON = 7;
const char* SERVICE_UUID = "19B10000-E8F2-537E-4F6C-D104768A1214";
const char* CHAR_UUID    = "19B10001-E8F2-537E-4F6C-D104768A1214";

byte compteur = 0;

void setup() {
  pinMode(BOUTON, INPUT_PULLUP);  // appui = LOW
  Serial.begin(9600);

  if (!BLE.begin()) {
    Serial.println("Erreur démarrage BLE");
    while (true);
  }
}

void loop() {
  Serial.println("Recherche du coffre...");
  BLE.scanForUuid(SERVICE_UUID);

  BLEDevice coffre = BLE.available();
  while (!coffre) {
    coffre = BLE.available();
  }
  BLE.stopScan();

  Serial.println("Coffre trouvé, connexion...");
  if (!coffre.connect() || !coffre.discoverAttributes()) {
    Serial.println("Échec de connexion");
    return;
  }

  BLECharacteristic commande = coffre.characteristic(CHAR_UUID);
  if (!commande || !commande.canWrite()) {
    Serial.println("Caractéristique introuvable");
    coffre.disconnect();
    return;
  }

  Serial.println("Connecté !");

  while (coffre.connected()) {
    if (digitalRead(BOUTON) == LOW) {
      compteur++;                       // valeur différente à chaque appui
      commande.writeValue(compteur);
      Serial.println("Commande envoyée");

      delay(50);                        // anti-rebond
      while (digitalRead(BOUTON) == LOW);  // attend le relâchement
      delay(50);
    }
  }

  Serial.println("Déconnecté");
}