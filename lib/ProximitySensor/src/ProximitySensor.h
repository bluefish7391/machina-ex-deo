
#include <Arduino.h>
#include <config.h>
#include "ServoMotor.h"
#include "PowerManager.h"

enum class ProximitySensorResult : uint8_t { 
	InputNotHeld, Success, NoPower, Turning 
};

class ProximitySensor {
public:
	ProximitySensor(ServoMotor servoMotor, PowerManager powerManager) 
		: servoMotor_(servoMotor), powerManager_(powerManager) {}
	ProximitySensorResult update(unsigned long now, bool inputHeld, bool prototypeBehind);

private:
	ServoMotor servoMotor_;
	PowerManager powerManager_;
	unsigned long lastPowerDeduction_ = 0;
	unsigned long lastSensorWrite_ = 0;
	uint8_t sensorVal_ = 0;

	void writeSensorReading(unsigned long now, bool prototypeBehind);
};