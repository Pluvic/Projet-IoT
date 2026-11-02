#include <Stepper.h>

const int stepsPerRevolution = 2048;

// Initialisation de la bibliothèque Stepper sur les broches D2, D4, D3, D5 (séquence IN1-IN3-IN2-IN4)
Stepper myStepper(stepsPerRevolution, 2, 4, 3, 5);

void setup() {
  myStepper.setSpeed(5); // Vitesse en tours par minute (RPM) - max autour de 10-15 RPM en 5V
}

void loop() {
  
  // Faire tourner d'un tour dans un sens
  myStepper.step(stepsPerRevolution);
  delay(1000);

  // Faire tourner d'un tour dans l'autre sens
  myStepper.step(-stepsPerRevolution);
  delay(1000);
}
