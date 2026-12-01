
#include <Arduino.h>
#include <ServoMotor.h>

void ServoMotor::begin() {
	servo_.attach(pin_);
}

void ServoMotor::update(unsigned long now, bool powered) {
	if (now - lastTurn_ < TURN_UPDATE_INTERVAL_MS) return;

	int angle = servo_.read();
	if (powered && angle < 90) servo_.write(angle + 1);
	else if (!powered && angle > 0) servo_.write(angle - 1);
	lastTurn_ = now;
}

void ServoMotor::setAngle(int angle) {
	servo_.write(angle);
}

int ServoMotor::getAngle() {
	return servo_.read();
}