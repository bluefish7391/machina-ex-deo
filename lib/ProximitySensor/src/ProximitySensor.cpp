
#include <Arduino.h>
#include "config.h"
#include "ProximitySensor.h"

ProximitySensorResult ProximitySensor::update(unsigned long now, bool inputHeld) {
	if (!inputHeld) {
		servoMotor_.update(now, false);
		return ProximitySensorResult::InputNotHeld;
	}

	if (now - lastPowerDeduction_ >= Config::PROXIMITY_COST_INTERVAL_MS
		&& !powerManager_.trySpend(Config::POWER_COST_PROXIMITY)) {
		servoMotor_.update(now, false);
		return ProximitySensorResult::NoPower;
	}

	servoMotor_.update(now, true);
	if (servoMotor_.getAngle() < 90) {
		return ProximitySensorResult::Turning;
	}

	return ProximitySensorResult::Success;
}