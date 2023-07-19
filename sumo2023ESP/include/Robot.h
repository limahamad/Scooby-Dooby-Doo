#include <Arduino.h>
#include <time.h>
// #include <Motor.h>
// #include <BWSensor.h>
// #include <IRSensors.h>


const int timeFor90Deg = 1;
const int delayAmount = 1000;
const int maxSpeed = 100;


struct Robot {
    public:
    void moveForward(Motor leftMotor, Motor rightMotor, int speed) {
        stopMotors(leftMotor, rightMotor);
        int mapedSpeed = map(speed, 0, 100, 0, 255);
        for(int i = 1;i<= mapedSpeed;i++){
            leftMotor.moveForward(mapedSpeed);
            rightMotor.moveForward(mapedSpeed);
        }
   
    }


    void moveBackward(Motor leftMotor, Motor rightMotor, int speed) {
        int mapedSpeed = map(speed, 0, 100, 0, 255);
        stopMotors(leftMotor, rightMotor);
        for(int i = 1;i<= mapedSpeed;i++){
            leftMotor.moveBackward(mapedSpeed);
            rightMotor.moveBackward(mapedSpeed);
        }
    }

    void moveRight(Motor leftMotor, Motor rightMotor, int speed, int posX, int posY) { 
        stopMotors(leftMotor, rightMotor);
        int motorSpeedR = map(posY, 100, 0, 0, 255);
        int motorSpeedL = map(posY, 100, 0, 0, 255);
        int xMapped = map(posX, 100, 0, 0, 255);
        motorSpeedR -= xMapped;
        motorSpeedL += xMapped;

        // Confine the range from 0 to 255
        if (motorSpeedL < 0) {
            motorSpeedL = 0;
        }

        if (motorSpeedR > 255) {
            motorSpeedR = 255;
        }

        leftMotor.moveForward(motorSpeedL);
        rightMotor.moveForward(motorSpeedR);
    }

    void moveLeft(Motor leftMotor, Motor rightMotor, int speed, int posX, int posY) { 
        stopMotors(leftMotor, rightMotor);
        int motorSpeedR = map(posY, 100, 0, 0, 255);
        int motorSpeedL = map(posY, 100, 0, 0, 255);
        int xMapped = map(posX, 100, 0, 0, 255);
        motorSpeedL -= xMapped;
        motorSpeedR += xMapped;

        // Confine the range from 0 to 255
        if (motorSpeedR < 0) {
            motorSpeedR = 0;
        }

        if (motorSpeedL > 255) {
            motorSpeedL = 255;
        }

        leftMotor.moveForward(motorSpeedL);
        rightMotor.moveForward(motorSpeedR);
        
    }

    void turnRight(Motor leftMotor, Motor rightMotor, int angleInDeg, const int timeFor90Deg) {
        int movementTime = timeFor90Deg * angleInDeg / 90;
        int stTime = millis();
        while(true) {
            rightMotor.stop();
            leftMotor.moveForward(maxSpeed);
            int curTime = millis();
            if (curTime - stTime > movementTime) {
                break;
            }
        }
    }

    void turnLeft(Motor leftMotor, Motor rightMotor, int angleInDeg, const int timeFor90Deg) {
        int movementTime = timeFor90Deg * angleInDeg / 90;
        int stTime = millis();
        while(true) {
            leftMotor.stop();
            rightMotor.moveForward(maxSpeed);
            int curTime = millis();
            if (curTime - stTime > movementTime) {
                break;
            }
        }
    }
    void stopMotors(Motor leftMotor, Motor rightMotor) {
        leftMotor.stop();
        rightMotor.stop();
    }

    void check(Motor leftMotor, Motor rightMotor) {
        moveForward(leftMotor , rightMotor, maxSpeed);
        delay(1000);
        stopMotors(leftMotor, rightMotor);
        moveBackward(leftMotor , rightMotor, maxSpeed);
        delay(1000);
        stopMotors(leftMotor, rightMotor);

        turnLeft(leftMotor, rightMotor, 90, 1);
        delay(1000);
        stopMotors(leftMotor, rightMotor);

        turnRight(leftMotor, rightMotor, 180, 2);
        delay(1000);
        stopMotors(leftMotor, rightMotor);
    }

    void moveBasedOnRPi(Motor leftMotor, Motor rightMotor, int angle, BWSensor BWL, BWSensor BWR){
        int readyAngle = 90 - abs(angle);
        if (angle >= 0){
            turnLeft(leftMotor, rightMotor, readyAngle, 250);
        }
        else{
            turnRight(leftMotor, rightMotor, readyAngle, 250);
        }
        moveForward(leftMotor, rightMotor, 90);
        // customDelay(leftMotor, rightMotor, BWL, BWR);
    
    }

    void moveBasedOnSensors(Motor leftMotor, Motor rightMotor, int curSensor, BWSensor BWL, BWSensor BWR, IRSensors IRsensors){
            if(IRsensors.getReading(IRsensors.sensorPins[1])==0){
                moveForward(leftMotor, rightMotor, maxSpeed);
            }
            else if (curSensor == 0 || curSensor == 3){
                turnLeft(leftMotor, rightMotor, IRsensors.sensorsMovementAngles[curSensor], timeFor90Deg);
                // customDelay(leftMotor, rightMotor, BWL, BWR);
            }
            else if (curSensor == 4 || curSensor == 2){
                turnRight(leftMotor, rightMotor, IRsensors.sensorsMovementAngles[curSensor], timeFor90Deg);
            }
        }

        void rotateLeft(Motor leftMotor, Motor rightMotor, IRSensors IRsensors){
            moveForward(leftMotor, rightMotor, 70);   
            long  st = millis();
            long newTime = millis();
            while((newTime - st) < 300){                
                if(IRsensors.getReading(0)==0){
                    // Serial.println("front");
                    moveForward(leftMotor, rightMotor, 100);   
                    return;         
                }
                newTime = millis();
                Serial.print("scooby");
            }
            leftMotor.moveBackward(50);
            rightMotor.moveForward(50);
        }

        void rotateRight(Motor leftMotor, Motor rightMotor){
            leftMotor.moveForward(maxSpeed);
            rightMotor.moveBackward(maxSpeed);
        }
    

};
