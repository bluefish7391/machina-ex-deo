
#pragma once
#include <Arduino.h>
#include <Servo.h>

class ServoMotor {
public:
	ServoMotor(uint8_t pin) : pin_(pin) {}
	void begin();
	void update(unsigned long now, bool powered);
	void setAngle(int angle);
	int getAngle();

private:
	Servo servo_;
	uint8_t pin_;

	unsigned long lastTurn_ = 0;
	static constexpr unsigned long TURN_UPDATE_INTERVAL_MS = 33;
};