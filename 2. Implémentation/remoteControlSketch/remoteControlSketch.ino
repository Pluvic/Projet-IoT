#include <Arduino_BMI270_BMM150.h>

const int BOUTON = 7;
const int FREQ_MS = 10;          // 100 Hz
const int MAX_ECHANTILLONS = 200; // 2 secondes max

float donnees[MAX_ECHANTILLONS][6];

void setup() {
  Serial.begin(115200);
  while (!Serial);
  pinMode(BOUTON, INPUT_PULLUP);

  if (!IMU.begin()) {
    Serial.println("Erreur IMU");
    while (true);
  }
  Serial.println("PRET");
}

void loop() {
  if (digitalRead(BOUTON) != LOW) return;

  // --- Enregistrement tant que le bouton est enfoncé ---
  int n = 0;
  float ax = 0, ay = 0, az = 0, gx = 0, gy = 0, gz = 0;
  unsigned long dernier = millis();

  while (digitalRead(BOUTON) == LOW) {
    if (millis() - dernier < FREQ_MS) continue;
    dernier += FREQ_MS;

    // On garde la dernière valeur connue si aucune nouvelle n'est dispo
    if (IMU.accelerationAvailable()) IMU.readAcceleration(ax, ay, az);
    if (IMU.gyroscopeAvailable())    IMU.readGyroscope(gx, gy, gz);

    if (n < MAX_ECHANTILLONS) {
      donnees[n][0] = ax; donnees[n][1] = ay; donnees[n][2] = az;
      donnees[n][3] = gx; donnees[n][4] = gy; donnees[n][5] = gz;
      n++;
    }
  }

  // --- Envoi au PC après le relâchement ---
  Serial.println("START");
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < 6; j++) {
      Serial.print(donnees[i][j], 4);
      if (j < 5) Serial.print(',');
    }
    Serial.println();
  }
  Serial.println("END");

  delay(200);  // anti-rebond
}