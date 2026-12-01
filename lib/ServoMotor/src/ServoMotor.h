
#pragma once
#include <Arduino.h>
#include <Servo.h>

class ServoMotor {
public:
	ServoMotor(uint8_t pin) : pin_(pin) {}
	void begin();
	void update(unsigned long now);

private:
	Servo servo_;
	uint8_t pin_;
};