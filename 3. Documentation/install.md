# Prérequis Arduino

## 1. Arduino IDE

- Télécharge et installe l'Arduino IDE 2.x depuis arduino.cc/en/software.
- Lance l'IDE puis ouvre Outils → Carte → Gestionnaire de cartes.
- Cherche Arduino Mbed OS Nano Boards et installe-le (version récente, qui supporte la Rev2). L'installation peut durer quelques minutes.
- Branche une carte, puis sélectionne Outils → Carte → Arduino Mbed OS Nano Boards → Arduino Nano 33 BLE, et le bon port dans Outils → Port.

## 2. Bibliothèques Arduino

Dans l'IDE : Outils → Gérer les bibliothèques, puis installe :
- ArduinoBLE: communication Bluetooth entre les deux cartes
- Arduino_BMI270_BMM150: lecture de l'IMU (accéléromètre et gyroscope) de la Rev2
- Stepper: pilotage du moteur (souvent déjà fournie avec l'IDE)
- Chirale_TensorFlowLite: exécution du modèle sur la carte (TensorFlow Lite Micro)