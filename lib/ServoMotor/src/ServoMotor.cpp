
#include <Arduino.h>
#include "ServoMotor.h"

void ServoMotor::begin() {
	servo_.attach(pin_);

	currentAngle_ = 0;
	targetAngle_ = 0;
	servo_.write(targetAngle_);
}

void ServoMotor::update(unsigned long now, bool powered) {
	if (now - lastTurn_ < TURN_UPDATE_INTERVAL_MS) return;

	if (powered && abs(targetAngle_ - currentAngle_) != 0) {
		currentAngle_ = targetAngle_ > currentAngle_
			? currentAngle_ + increment_ : currentAngle_ - increment_;
		servo_.write(currentAngle_);
	} else if (!powered && currentAngle_ > 0) {
		currentAngle_ = currentAngle_ - increment_;
		servo_.write(currentAngle_);
	}

	lastTurn_ = now;
}

void ServoMotor::setIncrement(uint8_t increment) { increment_ = increment; }
void ServoMotor::setTargetAngle(uint8_t angle) { targetAngle_ = angle; }