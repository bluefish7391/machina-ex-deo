#pragma once
#include <Arduino.h>
#include <LCD.h>
#include <OLED.h>
#include <hardwareSpecs.h>
#include <LED.h>
#include <Button.h>

enum class EndingType : uint8_t {
	ActivatedGODFIST, TurnedHead, FailedFlash
};

enum class EndingState : uint8_t {
	None, Cutscene, Message
};

enum class AuthorizationState : uint8_t {
	None, Phase1, Phase2, Phase3, Complete
};

class Ending {
public:
	Ending(LCD& lcd, OLED& oled, LED* const (&leds)[5], Button& pound)
		: lcd_(lcd), oled_(oled), leds_(leds), pound_(pound) {}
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
	LED* const (&leds_)[5];
	Button& pound_;

	EndingState endingState_;
	EndingType endingType_;
	AuthorizationState authorizationState_;

	unsigned long cutsceneStartTime_ = 0;
	unsigned long jumpscareLEDTimes_[5];

	const char* const* activeLines_ = nullptr;
	uint8_t activeLineCount_ = 0;

	unsigned long lastUpdate_ = 0;
	uint8_t currentLineIndex_ = 0;
};