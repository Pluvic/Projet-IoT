#include "Arduino_BMI270_BMM150.h"

float x, y, z;
const int BUTTON_PIN = 7;

void setup() {
    Serial.begin(9600);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    if (!IMU.begin()) {
        Serial.println("Failed to initialize IMU!");
        while (1);
    }

    Serial.print("Gyroscope sample rate = ");
    Serial.print(IMU.gyroscopeSampleRate());
    Serial.println(" Hz");
    Serial.println();
    Serial.println("Gyroscope in degrees/second");
}

void loop() {
    int stateButton = digitalRead(BUTTON_PIN);

    if (stateButton == LOW) {
        Serial.println("Gyroscopte informations: ");
        if (IMU.gyroscopeAvailable()) {
            IMU.readGyroscope(x, y, z);

            Serial.println("x : ");
            Serial.println(x);
            Serial.println("y : " );
            Serial.println(y);
            Serial.println("z : ");
            Serial.println(z);
        }
    }

    else {
        Serial.println("No action");
    }

    delay(500);
}