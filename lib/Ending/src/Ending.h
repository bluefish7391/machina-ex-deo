
#pragma once
#include <Arduino.h>
#include <LCD.h>
#include <OLED.h>
#include <hardwareSpecs.h>

enum class EndingType : uint8_t {
	Win, Loss
};

enum class EndingState: uint8_t {
	None, Cutscene, Message
};

class Ending {
public:
	Ending(LCD& lcd, OLED& oled) : lcd_(lcd), oled_(oled) {}
	void startEnding(EndingType type, unsigned long now);
	void startJumpscare(unsigned long now);
	void startAuthorization(unsigned long now);
	void startEndMessage(unsigned long now);

	void update(unsigned long now);
	void updateCutscene(unsigned long now);
	void updateJumpscare(unsigned long now);
	void updateAuthorization(unsigned long now);
	void updateEndMessage(unsigned long now);

private:
	LCD& lcd_;
	OLED& oled_;

	EndingState endingState_;
	EndingType endingType_;

	const char* const* activeLines_ = nullptr;
	uint8_t activeLineCount_ = 0;

	unsigned long lastUpdate_ = 0;
	uint8_t currentLineIndex_ = 0;
};