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
	space_.begin();
	one_.begin();

	lcd_.begin();
	oled_.begin();

	lcd_.setLine(0, " MACHINA EX DEO ");
	lcd_.setLine(1, "TAP [#] TO BEGIN");
	lcd_.update();
}

void GameMaster::update(unsigned long now) {
	space_.update(now);
	one_.update(now);

	switch (state_) {
		case GameState::Title: updateTitle(now); break;
		case GameState::Playing: updatePlaying(now); break;
		case GameState::Won: updateWon(now); break;
	}
}

//===============================================
// Game state specific update methods
//===============================================

void GameMaster::updateTitle(unsigned long now) {
	if (space_.wasPressed()) {
		if (!oled_.getInitialized()) {
			return;
		}

		randomSeed(micros() ^ analogRead(Pins::RANDOM_SOURCE));

		state_ = GameState::Playing;
		clearEverything();

		powerManager_.begin(now);
		qteManager_.begin(now);
	}
}

void GameMaster::updatePlaying(unsigned long now) {
	powerManager_.update(now);
	if (powerManager_.getPower() >= Config::POWER_TO_WIN) {
		state_ = GameState::Won;
		clearEverything();
		ending_.startEnding(EndingType::Win, now);
		return;
	}

	uint8_t power = powerManager_.getPower();
	char buf[OLED::MSG_LEN];
	snprintf(buf, OLED::MSG_LEN, "Power:%u/%u",
		static_cast<int>(power), 
		static_cast<int>(Config::POWER_TO_WIN));
	oled_.render(buf);

	if (messageActive_ && now - lastMessageDisplayed_ >= MESSAGE_LIFETIME) {
		lcd_.setLine(0, "");
		lcd_.update();

		messageActive_ = false;
	}

	if (one_.wasPressed()) {
		const uint8_t flashExitCode = flashBeacon_.activate(now);
		lcd_.setLine(0,
			flashExitCode == FlashResult::Success ? FLASH_SUCCESS_MSG
			: flashExitCode == FlashResult::NoPower ? INSUFFICIENT_POWER_MSG
			: flashExitCode == FlashResult::OnCooldown ? FLASH_COOLDOWN_MSG
			: "ERR: FLASH_MSG"
		);
		lcd_.update();

		messageActive_ = true;
		lastMessageDisplayed_ = now;
	}
	flashBeacon_.update(now);
}

void GameMaster::updateWon(unsigned long now) {
	ending_.update(now);
}

void GameMaster::clearEverything() {
	messageActive_ = false;

	lcd_.clear();
	oled_.clear();
}