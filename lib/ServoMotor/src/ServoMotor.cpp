
#include <Arduino.h>
#include "ServoMotor.h"

void ServoMotor::begin() {
	servo_.attach(pin_);

	angle_ = 0;
	servo_.write(angle_);
}

void ServoMotor::update(unsigned long now, bool powered) {
	if (now - lastTurn_ < TURN_UPDATE_INTERVAL_MS) return;

	if (powered && angle_ < 90) servo_.write(angle_ + 1);
	else if (!powered && angle_ > 0) servo_.write(angle_ - 1);
	lastTurn_ = now;
}

void ServoMotor::setIncrement(uint8_t increment) { increment_ = increment; }

void ServoMotor::setAngle(uint8_t angle) { angle_ = angle; }
uint8_t ServoMotor::getAngle() { return angle_; }