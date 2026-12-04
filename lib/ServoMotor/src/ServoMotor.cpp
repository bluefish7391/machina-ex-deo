
#include <Arduino.h>
#include "ServoMotor.h"

void ServoMotor::begin() {
	servo_.attach(pin_);

	currentAngle_ = 0;
	targetAngle_ = 0;
	servo_.write(targetAngle_);
}

void ServoMotor::update(unsigned long now) {
	if (targetAngle_ == currentAngle_ || - lastTurn_ < TURN_UPDATE_INTERVAL_MS) return;

	uint8_t diff = abs(targetAngle_ - currentAngle_);
	if (diff <= increment_) {
		currentAngle_ = targetAngle_;
	} else {
		currentAngle_ = targetAngle_ > currentAngle_
			? currentAngle_ + increment_ : currentAngle_ - increment_;
	}
	
	servo_.write(currentAngle_);
	lastTurn_ = now;
}

void ServoMotor::setIncrement(uint8_t increment) { 
	increment_ = increment == 0 ? 1 : increment; 
}

void ServoMotor::setTargetAngle(uint8_t angle) { 
	targetAngle_ = angle > 180 ? 180 : angle;
}

uint8_t ServoMotor::getCurrentAngle() const { return currentAngle_; }