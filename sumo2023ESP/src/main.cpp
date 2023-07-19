#include <Arduino.h>
#include <BWSensor.h>
#include <Motor.h>
#include <IRSensors.h>
#include <Robot.h>
#include <pushButton.h>
#include <Arduino.h>

bool goInside = 1;
// motors pins and channels
const int motorL_LPWM_pin = 19;
const int motorL_RPWM_pin = 21;
const int motorL_LPWM_channel = 0;
const int motorL_RPWM_channel = 1;

const int motorR_LPWM_pin = 22;
const int motorR_RPWM_pin = 23;
const int motorR_LPWM_channel = 2;
const int motorR_RPWM_channel = 3;

//middleFront ,rightFront , leftFront, right, left, back
int IRSensorsPins[IRSensorsNum] = {35, 33, 32, 34, 26, 25};

//BWSensors pins
const int BWPin_L = 15, BWPin_R = 18;

struct Motor leftMotor, rightMotor;
struct Robot Scooby_Doo;
struct IRSensors IRsensors;
struct BWSensor BWL, BWR;
struct pushButton pushButton;

void checkAllSensors() {
    // IRsensors.Check();
    BWL.check("BW_Left : ");
    BWR.check("BW_Right : ");
}

int recieveData() {
    String data = Serial.readStringUntil('\n'); 
    // Serial.print("You sent me : "); 
    // Serial.println(data); 
    int angle = data.toInt();
    return angle;
}

void sendData() {
    Serial.print(IRsensors.getCurrentSensor());
    Serial.print((BWL.isWhite() || BWR.isWhite()));
}

void BW(){
    if(BWL.isWhite()){
            Scooby_Doo.moveBackward(leftMotor, rightMotor, 90);
            delay(800);
            Scooby_Doo.turnRight(leftMotor, rightMotor, 500, 1 );
            delay(500);
        }
    else if(BWR.isWhite()){
        Scooby_Doo.moveBackward(leftMotor, rightMotor, 90);
        delay(800);
        Scooby_Doo.turnLeft(leftMotor, rightMotor, 90, 1 );
        delay(500);
    }
}


void customDelay(Motor leftMotor, Motor rightMotor, BWSensor BWL, BWSensor BWR, int ammount) {
    int stTime = millis();
    while(true){
        int curTime = millis();
        if (curTime - stTime > ammount)
            return;
    }
}

void interrR(){
    if(goInside)
        Scooby_Doo.moveBackward(leftMotor, rightMotor, 90);
    //customDelay(leftMotor, rightMotor, BWL, BWR, 500);
    // Scooby_Doo.turnLeft(leftMotor, rightMotor, 90, 1 );
    // customDelay(leftMotor, rightMotor, BWL, BWR, 500);

}

void interrL(){
    if(goInside)
        Scooby_Doo.moveBackward(leftMotor, rightMotor, 90);
    // customDelay(leftMotor, rightMotor, BWL, BWR, 500);
    // Scooby_Doo.turnRight(leftMotor, rightMotor, 500, 1 );
    // customDelay(leftMotor, rightMotor, BWL, BWR, 500);
}

// void interObst(){
//     if(goInside)
//         Scooby_Doo.moveForward(leftMotor, rightMotor, 90);
// }

void setup() {
    Serial.begin(9600);

    attachInterrupt(digitalPinToInterrupt(18), interrR, FALLING);
    attachInterrupt(digitalPinToInterrupt(15), interrL, FALLING);
    // attachInterrupt(digitalPinToInterrupt(IRsensors.sensorPins[0]), interObst, FALLING);

    IRsensors.setIRSensor(IRSensorsPins);
    BWL.setBWSensor(BWPin_L);
    BWR.setBWSensor(BWPin_R);
    pushButton.setPushButton();
    pushButton.setPushButton();
    leftMotor.setMotor(motorL_LPWM_pin, motorL_RPWM_pin, motorL_LPWM_channel, motorL_RPWM_channel);
    rightMotor.setMotor(motorR_LPWM_pin, motorR_RPWM_pin, motorR_LPWM_channel, motorR_RPWM_channel);


}

void loop() {
    goInside = pushButton.isOn();
    int flag = 0;

    // Serial.print(pushButton.getReading());
    //  int curSensor = IRsensors.getCurrentSensor();
    // Serial.print(IRsensors.getCurrentSensor());
    // Serial.print(curSensor);
    while(goInside){
        if(flag == 0){  
            delay(5000);
            flag = 1;
        }
        // int curSensor = IRsensors.getCurrentSensor();
        // Serial.print(IRsensors.getCurrentSensor());
        // Serial.print(curSensor);
        

        // if recieving from rspi
        // if(Serial.available() > 0) {
        //     int angle = recieveData();
        //     // Scooby_Doo.moveBasedOnRPi(leftMotor, rightMotor, angle, BWL, BWR);
        //     Scooby_Doo.moveForward(leftMotor, rightMotor,80);
        //     Serial.println(angle);
        //     // Serial.flush();
        // }

        // if depending only on sensors 
        // else {

            if(BWL.isWhite()){
                Scooby_Doo.moveBackward(leftMotor, rightMotor, 100);
                delay(800);
                Scooby_Doo.turnRight(leftMotor, rightMotor, 500, 1 );
                delay(500);
            }

            else if(BWR.isWhite()){
                Scooby_Doo.moveBackward(leftMotor, rightMotor, 100);
                delay(800);
                Scooby_Doo.turnLeft(leftMotor, rightMotor, 90, 1 );
                delay(500);
            }

            else if(IRsensors.getReading(0)==0){
                // Serial.println("front");
                Scooby_Doo.moveForward(leftMotor, rightMotor, 100);
                BW();             
            }

            else if (!IRsensors.getReading(1) || !IRsensors.getReading(3)){
                // Serial.print("right");
                rightMotor.stop();
                leftMotor.moveForward(maxSpeed);
            }

            else if (!IRsensors.getReading(4)|| !IRsensors.getReading(2)){
                // Serial.print("left");    
                leftMotor.stop();
                rightMotor.moveForward(maxSpeed);
               
            }

            else if(IRsensors.getCurrentSensor() == -1){
                Scooby_Doo.rotateLeft(leftMotor, rightMotor, IRsensors);
            }

            if(pushButton.isOff()){
                Scooby_Doo.stopMotors(leftMotor, rightMotor);
                break;
            }
        }
    // }
}
