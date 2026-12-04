
#include <Arduino.h>
#include "ServoMotor.h"

void ServoMotor::begin() {
	servo_.attach(pin_);

	currentAngle_ = 0;
	targetAngle_ = 0;
	servo_.write(targetAngle_);
}

void ServoMotor::update(unsigned long now) {
	if (targetAngle_ == currentAngle_ || now - lastTurn_ < TURN_UPDATE_INTERVAL_MS) return;

	bool forward = targetAngle_ > currentAngle_;
	uint8_t remaining = forward ? targetAngle_ - currentAngle_
	    : currentAngle_ - targetAngle_;
	uint8_t step = remaining < increment_ ? remaining : increment_;

	currentAngle_ = forward ? currentAngle_ + step : currentAngle_ - step;

	servo_.write(currentAngle_);
	lastTurn_ = now;
}

void ServoMotor::setIncrement(uint8_t increment) { 
	increment_ = increment == 0 ? 1 : increment; 
}

void ServoMotor::setTargetAngle(uint8_t angle) { 
	targetAngle_ = angle > 180 ? 180 : angle;
}

bool ServoMotor::isAtTarget() const { 
	return targetAngle_ == currentAngle_; 
}

void ServoMotor::snapTo(uint8_t angle) {
	targetAngle_ = currentAngle_ = angle > 180 ? 180 : angle;
	servo_.write(currentAngle_);
}