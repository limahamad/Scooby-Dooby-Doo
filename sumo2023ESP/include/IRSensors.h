#include <Arduino.h>

const int IRSensorsNum = 6;

struct IRSensors {
    public:
    int sensorPins[IRSensorsNum] = {35, 33, 32, 34, 26, 25};
    String sensorsNames[IRSensorsNum] = {"FrontRight" , "FrontMiddle", "FrontLeft", "Right", "Left", "Back"};

    int obstacle =  0;
    int noObstacle =  1;

    public:
    int sensorsMovementAngles[IRSensorsNum] = {90, 45, 0, 45, 90, 180};
    void setIRSensor(int pins[IRSensorsNum]) {
        for(int i = 0; i < IRSensorsNum; i++) {
            sensorPins[i] = pins[i];
            pinMode(sensorPins[i], INPUT);
        }
    }
    
    int* getReadings() {
        int ret[IRSensorsNum];
        for(int i = 0; i < IRSensorsNum; i++) {
            ret[i] = digitalRead(sensorPins[i]);
        }
        return ret;
    }

    int getReading(int pin) {
        return digitalRead(sensorPins[pin]);
    }
    
    int getCurrentSensor() {
        for(int i = 0; i < IRSensorsNum; i++) {
            if(digitalRead(sensorPins[i]) == obstacle) {
                return i;
            }     
        }
        return -1;
    }

    void Check() {
        for(int i = 0; i < IRSensorsNum; i++) {
            Serial.print(sensorsNames[i] + " : ");
            getReading(sensorPins[i]) ? Serial.print("noObstacle") : Serial.print("obstacle");
        }
    }

};