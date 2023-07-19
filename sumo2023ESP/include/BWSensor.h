#include <Arduino.h>

struct BWSensor {
    private:
    int sensorPin;
    int black =  1;
    int white =  0;

    public:
    void setBWSensor(int pin) {
        sensorPin = pin;
        pinMode(sensorPin, INPUT);
    }
   
    int getReading() {
        return digitalRead(sensorPin);
    }

    bool isWhite() {
        return (getReading() == white);
    }

    bool isBlack() {
        return (getReading() == black);
    }

    void check(String sensorName) {
        Serial.print(sensorName + " : ");
        isWhite() ? Serial.print("White") : Serial.print("Black");
        Serial.println();
    }
};