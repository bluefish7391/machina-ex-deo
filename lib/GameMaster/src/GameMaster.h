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

enum class GameState : uint8_t {
	Title, Playing, Won, Loss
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

	ServoMotor servoMotor_{Pins::PROXIMITY_SERVO};
	
	QTEManager qteManager_{lcd_, pound_};
	PowerManager powerManager_;
	Cameras cameras_{
		foyerLED_, kitchenLED_, 
		officeLED_, livingRoomLED_, powerManager_
	};
	ProximitySensor proximitySensor_{servoMotor_, powerManager_};
	FlashBeacon flashBeacon_{flashLED_, powerManager_};

	Prototype prototype_;
	GameState state_ = GameState::Title;
	Ending ending_;

	static constexpr char INSUFFICIENT_POWER_MSG[16] = "NEED MORE POWER";
	static constexpr char FLASH_COOLDOWN_MSG[16] = "FLASH COOLDOWN";
	static constexpr char FLASH_SUCCESS_MSG[16] = "FLASH SUCCESS";
	static constexpr char CAMERA_COOLDOWN_MSG[16] = "CAMS COOLDOWN";
	static constexpr char CAMERA_SUCCESS_MSG[16] = "CAMS SUCCESS";
	static constexpr char PROXIMITY_SENSOR_TURNING[16] = "TURNING...";

	void updateTitle(unsigned long now);
	void updatePlaying(unsigned long now);
	bool handlePowerAndWin(unsigned long now);
	bool handlePrototypeAndLoss(unsigned long now);
	void handleDeterrenceButtons(unsigned long now);
	char const* getSensorReading();
	void enterEnding(EndingType type, unsigned long now);
	void clearEverything(unsigned long now);
};