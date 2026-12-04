
#include <Arduino.h>
#include "config.h"
#include "ProximitySensor.h"

void ProximitySensor::begin() {
	servoMotor_.begin();
	reset();
}

ProximitySensorResult ProximitySensor::holdInput(unsigned long now, bool prototypeBehind) {
	if (now - lastPowerDeduction_ >= Config::PROXIMITY_COST_INTERVAL_MS) {
		if (!powerManager_.trySpend(Config::POWER_COST_PROXIMITY)) {
			return ProximitySensorResult::NoPower;
		}
		lastPowerDeduction_ = now;
	}

	servoPoweredThisUpdate_ = true;
	servoMotor_.setTargetAngle(90);
	if (!servoMotor_.isAtTarget()) {
		return ProximitySensorResult::Turning;
	}
	
	writeSensorReading(now, prototypeBehind);
	return ProximitySensorResult::Success;
}

void ProximitySensor::update(unsigned long now) {
	if (!servoPoweredThisUpdate_) servoMotor_.setTargetAngle(0);
	servoMotor_.update(now);
	servoPoweredThisUpdate_ = false;
}

void ProximitySensor::reset() {
	servoPoweredThisUpdate_ = false;
	sensorVal_ = 0;
	servoMotor_.snapTo(0);
}

void ProximitySensor::writeSensorReading(unsigned long now, bool prototypeBehind) {
	if (now - lastSensorWrite_ < Config::PROXIMITY_WRITE_INTERVAL_MS) return;

	sensorVal_ = prototypeBehind ? 239 : 12 + random(16);
	lastSensorWrite_ = now;
}

uint8_t ProximitySensor::readSensorVal() const {
	return sensorVal_;
}