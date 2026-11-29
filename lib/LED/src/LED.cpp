
#include <Arduino.h>
#include <LED.h>

void LED::setBrightness(uint8_t brightness) {
	digitalWrite(pin_, brightness);
}