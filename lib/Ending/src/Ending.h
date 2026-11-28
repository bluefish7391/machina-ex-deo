
#pragma once
#include <Arduino.h>
#include <LCD.h>
#include <OLED.h>
#include <hardwareSpecs.h>

enum class EndingType : uint8_t {
	Win
};

class Ending {
public:
	Ending(LCD& lcd, OLED& oled) : lcd_(lcd), oled_(oled) {}
	void setEndingType(EndingType type);
	void update();

private:
	LCD lcd_;
	OLED oled_;
	EndingType type_;
	uint8_t lastLinePrinted = 0;
	
	char goodEnding[8][22] = {
		"Dr. Geoffrey Kant",
		"survived a traumatic",
		"experience.",
		"Dr. Kant personally",
		"expunged all records",
		"of project Golem.",
		"His interns are",
		"confused!"
	};
};