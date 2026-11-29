
#pragma once
#include <Arduino.h>

class LED {
public:
	LED(uint8_t pin) : pin_(pin), brightness_(0) {}
	void begin();
	void dim();
	void maxBrightness();
	void turnOff();
	void setBrightness(uint8_t brightness); 
	uint8_t getBrightness() const { return brightness_; }

private:
	uint8_t pin_;
	uint8_t brightness_;
	static constexpr uint8_t MAX_BRIGHTNESS = 192;
};