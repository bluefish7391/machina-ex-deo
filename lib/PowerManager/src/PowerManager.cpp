#include <config.h>
#include <PowerManager.h>
#include <OLED.h>

PowerManager::PowerManager(QTEManager& qteManager) : qteManager_{qteManager} {}

void PowerManager::begin(unsigned long now) {
	lastPassivePowerGen_ = now;
	power_ = Config::POWER_START;
}

void PowerManager::update(unsigned long now) {
	runPassivePowerGen(now);
	runQTE(now);
}

void PowerManager::runPassivePowerGen(unsigned long now) {
	if (now - lastPassivePowerGen_ >= Config::PASSIVE_POWER_GEN_MS) {
		incrementPower(Config::PASSIVE_POWER_GEN_REWARD);
		lastPassivePowerGen_ = now;
	}
}

void PowerManager::runQTE(unsigned long now) {
	qteManager_.update(now);
	if (qteManager_.QTEActive()) {
		return;
	}

	incrementPower(qteManager_.collectPower());
}

void PowerManager::incrementPower(uint8_t amount) {
	power_ = min(Config::POWER_TO_WIN, power_ + amount);
}

bool PowerManager::trySpend(uint8_t amount) {
	if (amount > power_) return false;

	power_ -= amount;
	return true;
}