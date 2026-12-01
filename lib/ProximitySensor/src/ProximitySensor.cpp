
#include <Arduino.h>
#include "config.h"
#include "ProximitySensor.h"

ProximitySensorResult ProximitySensor::update(unsigned long now, bool inputHeld, bool prototypeBehind) {
	if (!inputHeld) {
		servoMotor_.update(now, false);
		return ProximitySensorResult::InputNotHeld;
	}

	if (now - lastPowerDeduction_ >= Config::PROXIMITY_COST_INTERVAL_MS) {
		if (!powerManager_.trySpend(Config::POWER_COST_PROXIMITY)) {
			servoMotor_.update(now, false);
			return ProximitySensorResult::NoPower;
		}
		lastPowerDeduction_ = now;
	}

	servoMotor_.update(now, true);
	if (servoMotor_.getAngle() < 90) {
		return ProximitySensorResult::Turning;
	}

	writeSensorReading(now, prototypeBehind);
	return ProximitySensorResult::Success;
}

void ProximitySensor::writeSensorReading(unsigned long now, bool prototypeBehind) {
	if (now - lastSensorWrite_ < Config::PROXIMITY_WRITE_INTERVAL_MS) return;

	sensorVal_ = prototypeBehind ? 239 : 12 + random(16);
	lastSensorWrite_ = now;
}