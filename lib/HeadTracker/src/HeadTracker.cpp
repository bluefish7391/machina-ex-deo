
#include <Arduino.h>
#include <HeadTracker.h>
#include <Wire.h>

void HeadTracker::begin() {
	Wire.begin();
	mpu_.initialize();
	reset();
}

void HeadTracker::update(unsigned long now) {
	if (now - lastCheck_ > Config::ROTATION_CHECK_INTERVAL_MS) {
		checkHeadRotating();
		lastCheck_ = now;
	}
}

bool HeadTracker::isHeadRotating() {
	return headRotating_;
}

void HeadTracker::checkHeadRotating() {
	int16_t gx, gy, gz;
	mpu_.getRotation(&gx, &gy, &gz);

	headRotating_ = gx > THRESHOLD_VAL || gx < -THRESHOLD_VAL
		|| gy > THRESHOLD_VAL || gy < -THRESHOLD_VAL
		|| gz > THRESHOLD_VAL || gz < -THRESHOLD_VAL;
}

void HeadTracker::reset() {
	headRotating_ = false;
}