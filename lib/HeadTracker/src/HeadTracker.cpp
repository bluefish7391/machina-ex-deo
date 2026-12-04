
#include <Arduino.h>
#include <HeadTracker.h>

void HeadTracker::begin() {
	mpu_.initialize();
}

bool HeadTracker::isHeadRotating() {
	return true;
}