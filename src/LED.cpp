#include <Arduino.h>
#include <LED.h>

LED::LED(byte p)
{
    _status = false;
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
    _pin = p;
    _blink_start = 0;
    _blinking = false;
}

void LED::on(void)
{
    _status = true;
}
void LED::off(void)
{
    _status = false;
}
void LED::toggle(void)
{
    _status = !_status;
}
void LED::check(void)
{
digitalWrite(_pin, _status);
_status = false;
}
void LED::blink(float freq)
{
int ms_tot = (int)(1000 / freq);
int ms_bl = (int)(ms_tot / 2);
if (millis() % ms_tot < ms_bl)
{
    _status = true;
}
else
{
    _status = false;
}
  }