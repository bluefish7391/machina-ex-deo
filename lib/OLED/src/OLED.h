#pragma once
#include <Arduino.h>
#include <Adafruit_SSD1306.h>

enum OLEDState {
	DisplayingPower,
};

class OLED {
public:
	OLED();
	void begin();
	bool getInitialized() const { return initialized_; }
	void setTextSize(uint8_t size);
	void render(const char* message);
	void clear();

	// Max total characters that can fit at size 1
	static constexpr uint8_t MSG_LEN = 168;

private:
	OLEDState state_;
	Adafruit_SSD1306 display_;
	bool initialized_ = false;

	static constexpr uint8_t WIDTH = 128, HEIGHT = 64;
	char currentMessage_[MSG_LEN] = "";
};