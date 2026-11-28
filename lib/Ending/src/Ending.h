
#pragma once
#include <Arduino.h>
#include <LCD.h>

enum class EndingType : uint8_t {
	Win
};

class Ending {
public:
	Ending(LCD& lcd) : lcd_(lcd) {}
	void setEndingType(EndingType type);
	void update();

private:
	LCD lcd_;
	EndingType type_;
	uint8_t lastLinePrinted = 0;
};