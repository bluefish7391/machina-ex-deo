#pragma once
#include <Arduino.h>
#include <LiquidCrystal.h>
#include <hardwareSpecs.h>

class LCD {
public:
	LCD(uint8_t rs, uint8_t en, uint8_t d4,
		uint8_t d5, uint8_t d6, uint8_t d7);
	void begin();
	void setLine(uint8_t lineNum, const char* line);
	void update();
	void clear();
	
	static constexpr uint8_t COLS = HardwareSpecs::LCD_WIDTH;
	static constexpr uint8_t ROWS = HardwareSpecs::LCD_HEIGHT;

private:
	LiquidCrystal lcd_;
	char currentMessage_[ROWS][COLS + 1] = {};
	char buffer_[ROWS][COLS + 1] = {};
};