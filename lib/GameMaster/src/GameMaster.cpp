#include <GameMaster.h>
#include <config.h>
#include <pins.h>
#include <hardwareSpecs.h>
#include <Ending.h>

GameMaster::GameMaster() : 
	lcd_(Pins::LCD_RS, Pins::LCD_EN, Pins::LCD_D4,
		Pins::LCD_D5, Pins::LCD_D6, Pins::LCD_D7), 
	powerManager_(qteManager_),
	ending_(lcd_, oled_, leds_, pound_) {}

void GameMaster::begin() {
	Serial.begin(9600);

	pound_.begin();
	one_.begin();
	two_.begin();
	three_.begin();

	flashLED_.begin();
	foyerLED_.begin();
	kitchenLED_.begin();
	officeLED_.begin();
	livingRoomLED_.begin();
	servoMotor_.begin();

	// headTracker_.begin();

	lcd_.begin();
	oled_.begin();

	lcd_.setLine(0, " MACHINA EX DEO ");
	lcd_.setLine(1, "TAP [#] TO BEGIN");
}

void GameMaster::update(unsigned long now) {
	pound_.update(now);
	one_.update(now);
	two_.update(now);
	three_.update(now);

	switch (state_) {
		case GameState::Title: updateTitle(now); break;
		case GameState::Intro: updateIntro(now); break;
		case GameState::Playing: updatePlaying(now); break;
		case GameState::Won: ending_.update(now); break;
		case GameState::Loss: ending_.update(now); break;
	}

	lcd_.update(now);
	oled_.update();
}

void GameMaster::updateTitle(unsigned long now) {
	if (!pound_.wasPressed()) return;
	if (!oled_.getInitialized()) {
		lcd_.setLine(1, "OLED start fail");
		return;
	}

	randomSeed(micros() ^ analogRead(Pins::RANDOM_SOURCE));

	clearEverything();
	lcd_.setLine(0, "Read the manual");
	lcd_.setLine(1, "Press # to skip");
	introStart_ = now;
	state_ = GameState::Intro;
}

void GameMaster::updateIntro(unsigned long now) {
	if (pound_.wasPressed() || now - introStart_ >= Config::INTRO_LENGTH_MS) {
		clearEverything();
		powerManager_.begin(now);
		qteManager_.begin(now);
		prototype_.begin(now);
		state_ = GameState::Playing;
	}
}

void GameMaster::updatePlaying(unsigned long now) {
	if (handlePowerAndWin(now)) return;
	if (handlePrototypeAndLoss(now)) return;

	handleDeterrenceInputs(now); // Only do this if not sabotaged, TBA

	cameras_.update(now);
	proximitySensor_.update(now);
	flashBeacon_.update(now);
}

bool GameMaster::handlePowerAndWin(unsigned long now) {
	powerManager_.update(now);

	uint8_t power = powerManager_.getPower();
	char buf[OLED::MSG_LEN];
	snprintf(buf, OLED::MSG_LEN, "Power:\n%u/%u",
		power, Config::POWER_TO_WIN);
	oled_.setMessage(buf);

	if (powerManager_.getPower() < Config::POWER_TO_WIN) {
		return false;
	}
	
	prototype_.die();
	enterEnding(EndingType::ActivatedGODFIST, now);
	return true;
}

bool GameMaster::handlePrototypeAndLoss(unsigned long now) {
	// headTracker_.update(now);
	// prototype_.notifyHeadTurn(headTracker_.isHeadRotating());
	prototype_.update(now);
	if (prototype_.killedPlayer()) {
		EndingType ending = EndingType::FailedFlash;
		if (prototype_.getLossType() == PrototypeLossType::TurnedHead) {
			ending = EndingType::TurnedHead;
		}
		enterEnding(ending, now);
		return true;
	}

	return false;
}

void GameMaster::handleDeterrenceInputs(unsigned long now) {
	char const* msg = nullptr;
	RoomID prototypeCurrentRoomID = prototype_.getCurrentRoomID();
	
	if (one_.wasPressed()) {
		switch (cameras_.activate(now, prototypeCurrentRoomID)) {
			case CameraResult::Success: msg = CAMERA_SUCCESS_MSG; break;
			case CameraResult::NoPower: msg = INSUFFICIENT_POWER_MSG; break;
			case CameraResult::OnCooldown: msg = CAMERA_COOLDOWN_MSG; break;
		}
	} else if (two_.isHeld()) {
		switch (proximitySensor_.holdInput(now, prototypeCurrentRoomID == RoomID::Bedroom)) {
			case ProximitySensorResult::Success:
				snprintf(proximityMessage_, OLED::MSG_LEN, 
					"Behind: %ucm", proximitySensor_.readSensorVal());
				msg = proximityMessage_;
				break;
			case ProximitySensorResult::Turning: msg = PROXIMITY_SENSOR_TURNING; break;
			case ProximitySensorResult::NoPower: msg = INSUFFICIENT_POWER_MSG; break;
		}
	} else if (three_.wasPressed()) {
		switch (flashBeacon_.activate(now)) {
			case FlashResult::Success: 
				msg = FLASH_SUCCESS_MSG;
				prototype_.getFlashed(now);
				break;
			case FlashResult::NoPower: msg = INSUFFICIENT_POWER_MSG; break;
			case FlashResult::OnCooldown: msg = FLASH_COOLDOWN_MSG; break;
		}
	}

	if (msg != nullptr) lcd_.notify(msg, now);
}

void GameMaster::enterEnding(EndingType type, unsigned long now) {
	state_ = (type == EndingType::ActivatedGODFIST) ? GameState::Won : GameState::Loss;
	clearEverything();
	ending_.startEnding(type, now);
}

void GameMaster::clearEverything() {
	cameras_.reset();
	proximitySensor_.reset();
	flashBeacon_.reset();
	lcd_.clear();
	oled_.clear();
}