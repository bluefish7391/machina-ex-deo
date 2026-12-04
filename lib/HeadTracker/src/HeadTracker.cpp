
#include <Arduino.h>
#include <HeadTracker.h>

void HeadTracker::begin() {
	mpu_.initialize();
}

bool HeadTracker::isHeadRotating() {
	int16_t gx, gy, gz;
	mpu_.getRotation(&gx, &gy, &gz);

	return gx > THRESHOLD_VAL
		|| gy > THRESHOLD_VAL
		|| gz > THRESHOLD_VAL;
}