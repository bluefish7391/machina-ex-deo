
#pragma once
#include <Arduino.h>
#include <LCD.h>
#include <OLED.h>
#include <hardwareSpecs.h>

enum class EndingType : uint8_t {
	Win, Loss
};

class Ending {
public:
	Ending(LCD& lcd, OLED& oled) : lcd_(lcd), oled_(oled) {}
	void setEndingType(EndingType type, unsigned long now);
	void update(unsigned long now);

private:
	LCD& lcd_;
	OLED& oled_;
	const char* const* activeLines_ = nullptr;
	uint8_t activeLineCount_ = 0;

	unsigned long lastUpdate_ = 0;
	uint8_t currentLineIndex_ = 0;
};