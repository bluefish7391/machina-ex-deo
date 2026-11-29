#pragma once
#include <pins.h>
#include <Button.h>
#include <PowerManager.h>
#include <OLED.h>
#include <LCD.h>
#include <QTEManager.h>
#include <LED.h>
#include <FlashBeacon.h>
#include <Ending.h>

enum class GameState : uint8_t {
	Title,
	Playing,
	Won
};

class GameMaster {
public:
	GameMaster();
	void begin();
	void update(unsigned long now);

private:
	Button space_{Pins::SPACE};
	Button one_{Pins::ONE};

	OLED oled_;
	LCD lcd_;
	
	QTEManager qteManager_{lcd_, space_};
	PowerManager powerManager_;
	LED flashLed_{Pins::FLASH_LED};
	FlashBeacon flashBeacon_{flashLed_, powerManager_};

	GameState state_ = GameState::Title;
	Ending ending_;

	static constexpr unsigned long MESSAGE_LIFETIME = 4000;
	const char INSUFFICIENT_POWER_MSG[16] = "NEED MORE POWER";
	const char FLASH_COOLDOWN_MSG[16] = "FLASH COOLDOWN";
	const char FLASH_SUCCESS_MSG[16] = "FLASH SUCCESS";
	bool messageActive_ = false;
	unsigned long lastMessageDisplayed_ = 0;

	void updateTitle(unsigned long now);
	void updatePlaying(unsigned long now);
	void updateWon(unsigned long now);
	void notify(const char* message, unsigned long now);
	void updateNotification(unsigned long now);
	void clearEverything();
};