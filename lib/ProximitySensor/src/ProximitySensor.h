
#pragma once
#include <Arduino.h>
#include <config.h>
#include "ServoMotor.h"
#include "PowerManager.h"

enum class ProximitySensorResult : uint8_t { 
	Success, NoPower, Turning 
};

class ProximitySensor {
public:
	ProximitySensor(ServoMotor& servoMotor, PowerManager& powerManager) 
		: servoMotor_(servoMotor), powerManager_(powerManager) {}
	void begin();

	ProximitySensorResult holdInput(unsigned long now, bool prototypeBehind);
	void update(unsigned long now);
	void reset();
	uint8_t readSensorVal() const;

private:
	ServoMotor& servoMotor_;
	PowerManager& powerManager_;
	
	bool servoPoweredThisUpdate_ = false;
	unsigned long lastPowerDeduction_ = 0;
	unsigned long lastSensorWrite_ = 0;
	uint8_t sensorVal_ = 0;

	static constexpr uint8_t SENSING_ANGLE = 90;
	static constexpr uint8_t RESTING_ANGLE = 0;

	void writeSensorReading(unsigned long now, bool prototypeBehind);
};