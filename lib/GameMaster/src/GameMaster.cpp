#include <GameMaster.h>
#include <config.h>
#include <pins.h>
#include <hardwareSpecs.h>
#include <Ending.h>

GameMaster::GameMaster() : 
	lcd_(Pins::LCD_RS, Pins::LCD_EN, Pins::LCD_D4,
		Pins::LCD_D5, Pins::LCD_D6, Pins::LCD_D7), 
	powerManager_(qteManager_),
	ending_(lcd_, oled_) {}

void GameMaster::begin() {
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

	lcd_.begin();
	oled_.begin();

	lcd_.setLine(0, " MACHINA EX DEO ");
	lcd_.setLine(1, "TAP [#] TO BEGIN");
	lcd_.update(millis());
}

void GameMaster::update(unsigned long now) {
	pound_.update(now);
	one_.update(now);
	two_.update(now);
	three_.update(now);

	switch (state_) {
		case GameState::Title: updateTitle(now); break;
		case GameState::Playing: updatePlaying(now); break;
		case GameState::Won: ending_.update(now); break;
		case GameState::Loss: ending_.update(now); break;
	}
}

void GameMaster::updateTitle(unsigned long now) {
	if (!pound_.wasPressed()) return;
	if (!oled_.getInitialized()) {
		lcd_.setLine(1, "OLED start fail");
		lcd_.update(now);
		return;
	}

	randomSeed(micros() ^ analogRead(Pins::RANDOM_SOURCE));

	clearEverything(now);
	powerManager_.begin(now);
	qteManager_.begin(now);
	prototype_.begin(now);
	state_ = GameState::Playing;
}

void GameMaster::updatePlaying(unsigned long now) {
	if (handlePowerAndWin(now)) return;
	if (handlePrototypeAndLoss(now)) return;

	RoomID prototypeCurrentRoomID = prototype_.getCurrentRoomID();
	// Perhaps make "handleDeterrenceSystems", 
	// always update but only pass in whether button is pressed if not sabotaged
	handleDeterrenceButtons(now); // Only do this if not sabotaged, TBA
	cameras_.update(now);
	flashBeacon_.update(now);

	lcd_.update(now);
}

bool GameMaster::handlePowerAndWin(unsigned long now) {
	powerManager_.update(now);

	uint8_t power = powerManager_.getPower();
	char buf[OLED::MSG_LEN];
	snprintf(buf, OLED::MSG_LEN, "Power:\n%u/%u",
		power, Config::POWER_TO_WIN);
	oled_.render(buf);

	if (powerManager_.getPower() < Config::POWER_TO_WIN) {
		return false;
	}
	
	prototype_.die();
	enterEnding(EndingType::Win, now);
	return true;
}

bool GameMaster::handlePrototypeAndLoss(unsigned long now) {
	prototype_.update(now);
	if (prototype_.killedPlayer()) {
		enterEnding(EndingType::Loss, now);
		return true;
	}

	return false;
}

void GameMaster::handleDeterrenceButtons(unsigned long now) {
	char const* msg = nullptr;
	RoomID prototypeCurrentRoomID = prototype_.getCurrentRoomID();
	
	if (one_.wasPressed()) {
		switch (cameras_.activate(now, prototypeCurrentRoomID)) {
			case CameraResult::Success: msg = CAMERA_SUCCESS_MSG; break;
			case CameraResult::NoPower: msg = INSUFFICIENT_POWER_MSG; break;
			case CameraResult::OnCooldown: msg = CAMERA_COOLDOWN_MSG; break;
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

	ProximitySensorResult proximitySensorResult = proximitySensor_.update(
		now, two_.isHeld(), prototypeCurrentRoomID == RoomID::Bedroom
	);
	switch (proximitySensorResult) {
		case ProximitySensorResult::InputNotHeld: break;
		case ProximitySensorResult::Success: msg = getSensorReading(); break;
		case ProximitySensorResult::Turning: msg = PROXIMITY_SENSOR_TURNING; break;
		case ProximitySensorResult::NoPower: msg = INSUFFICIENT_POWER_MSG; break;
	}

	if (msg != nullptr) lcd_.notify(msg, now);
}

char const* GameMaster::getSensorReading() {
	char buf[HardwareSpecs::LCD_WIDTH];
	snprintf(buf, HardwareSpecs::LCD_WIDTH, 
		"Behind: %ucm", proximitySensor_.readSensorVal());
	return buf;
};

void GameMaster::enterEnding(EndingType type, unsigned long now) {
	state_ = (type == EndingType::Win) ? GameState::Won : GameState::Loss;
	clearEverything(now);
	ending_.startEnding(type, now);
}

void GameMaster::clearEverything(unsigned long now) {
	flashBeacon_.reset();
	cameras_.reset();
	lcd_.clear();
	lcd_.update(now);
	oled_.clear();
}