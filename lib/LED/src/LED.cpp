
#include <Arduino.h>
#include <LED.h>

LED::LED(uint8_t pin) : pin_(pin), brightness_(0) {
    pinMode(pin_, OUTPUT);
    analogWrite(pin_, 0);
}

void LED::dim() {
	if (brightness_ <= 5) setBrightness(0);
	else setBrightness(brightness_ - 5);
}

void LED::maxBrightness() {
	setBrightness(MAX_BRIGHTNESS);
}

void LED::turnOff() {
	setBrightness(0);
}

void LED::setBrightness(uint8_t brightness) {
	brightness_ = brightness;
	analogWrite(pin_, brightness);
}

uint8_t LED::getBrightness() {
	return brightness_;
}