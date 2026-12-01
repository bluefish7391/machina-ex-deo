
#include <Arduino.h>
#include "ProximitySensor.h"

void ProximitySensor::update(unsigned long now) {
	servoMotor_.update(now);
}