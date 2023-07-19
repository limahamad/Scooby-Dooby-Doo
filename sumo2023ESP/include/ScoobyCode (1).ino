//***********************************************************************************************************
//***********************************************************************************************************
#include <Arduino.h>

//Black and White Sensors
  const int black =  1;
  const int white =  0;
  #define BW_Left    15
  #define BW_Right   18 
// //Pushbutton
  const int ON =  2;
  const int OFF =  2;
  #define pushButton 4
//Obstacle Sensors
  const int obstacle =  0;
  const int noObstacle =  1;
  #define Obst_leftFront  32
  #define Obst_center     35
  #define Obst_rightFront 33
  #define Obst_leftBack   26
  #define Obst_rightBack  34
//Motor Drivers
  const int freq = 1000;
  const int res = 8;
  //Channels
  #define leftMotor_LPWM_channel  0
  #define leftMotor_RPWM_channel  1
  #define rightMotor_LPWM_channel  2
  #define rightMotor_RPWM_channel  3
  //Pins
  #define leftMotor_LPWM_pin  19
  #define leftMotor_RPWM_pin  21
  #define rightMotor_LPWM_pin  22
  #define rightMotor_RPWM_pin  23
  //Directions
  const int leftMotorForward = leftMotor_RPWM_channel;
  const int leftMotorBackward = leftMotor_LPWM_channel;
  const int rightMotorForward = rightMotor_LPWM_channel;
  const int rightMotorBackward = rightMotor_RPWM_channel;
//***********************************************************************************************************
//***********************************************************************************************************


void CheckingSensors(){
  int leftF = digitalRead(Obst_leftFront);
  Serial.print("Left Front: ");
  if(leftF==obstacle) Serial.println("Obstacle");
  else Serial.println("No Obstacle");

  int cent = digitalRead(Obst_center);
  Serial.print("Center: ");
  if(cent==obstacle) Serial.println("Obstacle");
  else Serial.println("No Obstacle");

  int rightF = digitalRead(Obst_rightFront);
  Serial.print("Right Front: ");
  if(rightF==obstacle) Serial.println("Obstacle");
  else Serial.println("No Obstacle");

  int leftB = digitalRead(Obst_leftBack);
  Serial.print("Left Back: ");
  if(leftB==obstacle) Serial.println("Obstacle");
  else Serial.println("No Obstacle");

  int rightB = digitalRead(Obst_rightBack);
  Serial.print("Right Back: ");
  if(rightB==obstacle) Serial.println("Obstacle");
  else Serial.println("No Obstacle");

  int bwright = digitalRead(BW_Right);
  Serial.print("BW Right: ");
  if(bwright==black) Serial.println("Black");
  else Serial.println("White");

  int bwleft = digitalRead(BW_Left);
  Serial.print("BW Left: ");
  if(bwleft==black) Serial.println("Black");
  else Serial.println("White");
  Serial.println("-------------------------------------------------");
  delay(500);
}
void CheckingMotors(){
  ledcWrite(leftMotorForward, 255);
  ledcWrite(rightMotorForward, 255);
  ledcWrite(rightMotorBackward, 0);
  ledcWrite(leftMotorBackward, 0);
  delay(1000);
  ledcWrite(leftMotorForward, 0);
  ledcWrite(rightMotorForward, 0);
  ledcWrite(rightMotorBackward, 255);
  ledcWrite(leftMotorBackward, 255);
  delay(1000);
}
//***********************************************************************************************************
//***********************************************************************************************************

void setup() {
//Serial Communication
  Serial.begin(9600);
//Black and White Sensors
    pinMode(BW_Left,INPUT);
    pinMode(BW_Right,INPUT);
//PushButton
    pinMode(pushButton,INPUT_PULLUP);
//Obstacle Sensors
    pinMode(Obst_leftFront,INPUT);
    pinMode(Obst_center,INPUT);
    pinMode(Obst_rightFront,INPUT);
    pinMode(Obst_leftBack,INPUT);
    pinMode(Obst_rightBack,INPUT);
    
//Motor Drivers
  //Setting up channels
  ledcSetup(leftMotor_LPWM_channel,freq,res);
  ledcSetup(leftMotor_RPWM_channel,freq,res);
  ledcSetup(rightMotor_LPWM_channel,freq,res);
  ledcSetup(rightMotor_RPWM_channel,freq,res);
  //Attaching pins
  ledcAttachPin(leftMotor_LPWM_pin,leftMotor_LPWM_channel);
  ledcAttachPin(leftMotor_RPWM_pin,leftMotor_RPWM_channel);
  ledcAttachPin(rightMotor_LPWM_pin,rightMotor_LPWM_channel);
  ledcAttachPin(rightMotor_RPWM_pin,rightMotor_RPWM_channel);
}
//***********************************************************************************************************
//***********************************************************************************************************
void loop() {
  CheckingSensors();
  CheckingMotors();
}

