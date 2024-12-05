#ifndef LED_h
#define LED_h

#include <Arduino.h>

class LED
{
private:
    byte _pin;
    unsigned long _blink_start;
    boolean _blinking;
    boolean _status;

public:
    LED(byte p);
    void on(void);
    void off(void);
    void toggle(void);
    void check(void);
    void blink(float freq);
};

#endif