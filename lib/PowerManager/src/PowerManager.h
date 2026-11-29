
#pragma once
#include <Arduino.h>
#include <config.h>
#include <QTEManager.h>

class OLED;
class QTEManager;

class PowerManager {
public:
	PowerManager(QTEManager& qteManager);
	void begin(unsigned long now);
	void update(unsigned long now);
	void incrementPower(uint8_t amount);
	boolean trySpend(uint8_t amount);
	uint8_t getPower() const { return power_; };

private:
	void runPassivePowerGen(unsigned long now);
	void runQTE(unsigned long now);

	uint8_t power_ = Config::POWER_START;
	unsigned long lastPassivePowerGen_ = 0;

	QTEManager& qteManager_;
};