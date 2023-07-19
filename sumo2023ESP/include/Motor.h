#include <Arduino.h>

struct Motor {
    private:
    int LPWM_pin, RPWM_pin;
    int LPWM_channel, RPWM_channel;
    int freq = 1000;
    int res = 8;

    public:
    void setMotor(int Lpin, int Rpin, int L_channel, int R_channel) {
        LPWM_pin = Lpin;
        RPWM_pin = Rpin;
        LPWM_channel = L_channel;
        RPWM_channel = R_channel;
        setMode();
    }

    void setMode() { 
        ledcSetup(LPWM_channel, freq, res);
        ledcSetup(RPWM_channel, freq, res);
        ledcSetup(LPWM_channel, freq, res);
        ledcSetup(RPWM_channel, freq, res);
    
        ledcAttachPin(LPWM_pin, LPWM_channel);
        ledcAttachPin(RPWM_pin, RPWM_channel);
        ledcAttachPin(LPWM_pin, LPWM_channel);
        ledcAttachPin(RPWM_pin, RPWM_channel);
    }
   
    void moveBackward(int speed) { 
        int reverse_Pin = LPWM_channel;
        int forward_Pin = RPWM_channel;
        int speedMapped = map(speed, 0, 100, 0, 255);
        ledcWrite(reverse_Pin, speedMapped);
        ledcWrite(forward_Pin, 0);
    }
    
    void moveForward(int speed) { 
        int forward_Pin = RPWM_channel;
        int reverse_Pin = LPWM_channel;
        int speedMapped = map(speed, 0, 100, 0, 255);
        ledcWrite(reverse_Pin, 0);
        ledcWrite(forward_Pin, speedMapped);
    }

    void stop() {
        ledcWrite(RPWM_channel, 0);
        ledcWrite(LPWM_channel, 0);
    }
};