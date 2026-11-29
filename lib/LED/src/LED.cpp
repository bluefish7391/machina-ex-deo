
#include <Arduino.h>
#include <LED.h>

void LED::setBrightness(uint8_t brightness) {
	brightness_ = brightness;
	digitalWrite(pin_, brightness);
}

uint8_t LED::getBrightness() {
	return brightness_;
}