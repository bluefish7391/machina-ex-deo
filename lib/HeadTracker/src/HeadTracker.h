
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
	MPU6050 mpu_;
	static constexpr int16_t THRESHOLD_VAL = 
		Config::THRESHOLD_DEG_PER_SEC
		* Config::ROTATION_CONVERSION_FACTOR;
};