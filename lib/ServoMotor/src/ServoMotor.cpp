
#include <Arduino.h>
#include <ServoMotor.h>

void ServoMotor::begin() {
	servo_.attach(pin_);
}

void ServoMotor::update(unsigned long now) {

}