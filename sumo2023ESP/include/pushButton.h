#include <Arduino.h>

class pushButton{
    public:
    int ON = 1;
    int OFF = 0;
    int pushButtonPin = 4;
    public:
    void setPushButton() {
        pinMode(pushButtonPin, INPUT_PULLUP);
    }

    bool isOn() {
        return ((digitalRead(pushButtonPin)) == 0);
    }

    bool isOff(){
        return((digitalRead(pushButtonPin)));
    }
    bool getReading(){
        return digitalRead(pushButtonPin);
    }
};


