
#pragma once
#include <Arduino.h>
#include <config.h>
#include <MPU6050.h>

class HeadTracker {
public:
	HeadTracker() {};
	void begin();
	bool isHeadRotating();

private:
	MPU6050 mpu;
};