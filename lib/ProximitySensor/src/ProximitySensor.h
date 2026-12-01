
#include <Arduino.h>
#include <config.h>
#include "ServoMotor.h"

class ProximitySensor {
public:
	ProximitySensor(ServoMotor servoMotor) : servoMotor_(servoMotor) {}
	void update(unsigned long now);

private:
	ServoMotor servoMotor_;
};