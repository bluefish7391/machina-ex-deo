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
#include <Prototype.h>
#include <Cameras.h>
#include "ServoMotor.h"
#include "ProximitySensor.h"
#include "HeadTracker.h"

enum class GameState : uint8_t {
	Title, Intro, Playing, Won, Loss
};

class GameMaster {
public:
	GameMaster();
	void begin();
	void update(unsigned long now);

private:
	Button pound_{Pins::POUND};
	Button one_{Pins::ONE};
	Button two_{Pins::TWO};
	Button three_{Pins::THREE};

	OLED oled_;
	LCD lcd_;

	LED flashLED_{Pins::FLASH_LED};
	LED foyerLED_{Pins::CAMERA_FOYER_LED};
	LED kitchenLED_{Pins::CAMERA_KITCHEN_LED};
	LED officeLED_{Pins::CAMERA_OFFICE_LED};
	LED livingRoomLED_{Pins::CAMERA_LIVING_ROOM_LED};
	LED* leds_[5] = {&flashLED_, &foyerLED_, 
		&kitchenLED_, &officeLED_, &livingRoomLED_ };

	ServoMotor servoMotor_{Pins::PROXIMITY_SERVO};
	
	QTEManager qteManager_{lcd_, pound_};
	PowerManager powerManager_;
	Cameras cameras_{
		foyerLED_, kitchenLED_, 
		officeLED_, livingRoomLED_, powerManager_
	};
	ProximitySensor proximitySensor_{servoMotor_, powerManager_};
	FlashBeacon flashBeacon_{flashLED_, powerManager_};

	// HeadTracker headTracker_;
	Prototype prototype_;

	unsigned long introStart_ = 0;
	GameState state_ = GameState::Title;
	Ending ending_;

	const char INSUFFICIENT_POWER_MSG[16] = "NEED MORE POWER";
	const char FLASH_COOLDOWN_MSG[16] = "FLASH COOLDOWN";
	const char FLASH_SUCCESS_MSG[16] = "FLASH SUCCESS";
	const char CAMERA_COOLDOWN_MSG[16] = "CAMS COOLDOWN";
	const char CAMERA_SUCCESS_MSG[16] = "CAMS SUCCESS";
	const char PROXIMITY_SENSOR_TURNING[16] = "TURNING...";
	char proximityMessage_[16] = {};

	void updateTitle(unsigned long now);
	void updateIntro(unsigned long now);
	void updatePlaying(unsigned long now);
	bool handlePowerAndWin(unsigned long now);
	bool handlePrototypeAndLoss(unsigned long now);
	void handleDeterrenceInputs(unsigned long now);
	void enterEnding(EndingType type, unsigned long now);
	void clearEverything();
};