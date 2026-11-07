#include <Stepper.h>

Stepper monMoteur(2048, 8, 10, 9, 11);  // ordre IN1, IN3, IN2, IN4
const int LED = 2;

void setup() {
  pinMode(LED, OUTPUT);
  monMoteur.setSpeed(10);  // tours/minute
}

void loop() {
  digitalWrite(LED, HIGH);
  monMoteur.step(512);     // quart de tour dans un sens
  delay(2000);

  digitalWrite(LED, LOW);
  monMoteur.step(-512);    // retour dans l'autre sens
  delay(2000);
}
