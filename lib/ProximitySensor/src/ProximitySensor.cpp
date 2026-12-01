
#include <Arduino.h>
#include "config.h"
#include "ProximitySensor.h"

void ProximitySensor::holdInput() {
	inputHeldThisUpdate_ = true;
}

ProximitySensorResult ProximitySensor::update(unsigned long now, bool prototypeBehind) {
	if (!inputHeldThisUpdate_) {
		active_ = false;
		servoMotor_.update(now, false);
		return ProximitySensorResult::InputNotHeld;
	}

	inputHeldThisUpdate_ = false;
	if (now - lastPowerDeduction_ >= Config::PROXIMITY_COST_INTERVAL_MS) {
		if (!powerManager_.trySpend(Config::POWER_COST_PROXIMITY)) {
			active_ = false;
			servoMotor_.update(now, false);
			return ProximitySensorResult::NoPower;
		}
		lastPowerDeduction_ = now;
	}

	servoMotor_.update(now, true);
	if (servoMotor_.getAngle() < 90) {
		active_ = false;
		return ProximitySensorResult::Turning;
	}

	active_ = true;
	writeSensorReading(now, prototypeBehind);
	return ProximitySensorResult::Success;
}

void ProximitySensor::writeSensorReading(unsigned long now, bool prototypeBehind) {
	if (now - lastSensorWrite_ < Config::PROXIMITY_WRITE_INTERVAL_MS) return;

	sensorVal_ = prototypeBehind ? 239 : 12 + random(16);
	lastSensorWrite_ = now;
}

bool ProximitySensor::isActive() const {
	return active_;
}

uint8_t ProximitySensor::readSensorVal() const {
	if (!active_) return 0;
	return sensorVal_;
}