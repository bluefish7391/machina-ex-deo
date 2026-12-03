
#pragma once
#include <Arduino.h>
#include <Servo.h>

class ServoMotor {
public:
	ServoMotor(uint8_t pin) : pin_(pin) {}
	void begin();
	void update(unsigned long now, bool powered);
	void setIncrement(uint8_t increment);
	void setAngle(uint8_t angle);
	uint8_t getAngle();

private:
	Servo servo_;
	uint8_t pin_;

	uint8_t increment_ = 1;
	uint8_t angle_ = 0;
	unsigned long lastTurn_ = 0;
	static constexpr unsigned long TURN_UPDATE_INTERVAL_MS = 30;
};