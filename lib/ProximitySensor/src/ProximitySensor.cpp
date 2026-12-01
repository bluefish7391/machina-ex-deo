
#include <Arduino.h>
#include "config.h"
#include "ProximitySensor.h"

ProximitySensorResult ProximitySensor::holdInput(unsigned long now) {
	if (now - lastPowerDeduction_ >= Config::PROXIMITY_COST_INTERVAL_MS) {
		if (!powerManager_.trySpend(Config::POWER_COST_PROXIMITY)) {
			servoMotor_.update(now, false);
			return ProximitySensorResult::NoPower;
		}
		lastPowerDeduction_ = now;
	}

	servoPoweredThisUpdate_ = true;
	if (servoMotor_.getAngle() < 90) {
		return ProximitySensorResult::Turning;
	}

	return ProximitySensorResult::Success;
}

void ProximitySensor::update(unsigned long now, bool prototypeBehind) {
	servoMotor_.update(now, servoPoweredThisUpdate_);
	writeSensorReading(now, prototypeBehind);
}

void ProximitySensor::reset() {
	servoMotor_.setAngle(0);
}

void ProximitySensor::writeSensorReading(unsigned long now, bool prototypeBehind) {
	if (now - lastSensorWrite_ < Config::PROXIMITY_WRITE_INTERVAL_MS) return;

	sensorVal_ = prototypeBehind ? 239 : 12 + random(16);
	lastSensorWrite_ = now;
}

uint8_t ProximitySensor::readSensorVal() const {
	return sensorVal_;
}