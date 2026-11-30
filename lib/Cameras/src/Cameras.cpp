
#include <Arduino.h>
#include <Cameras.h>
#include <House.h>

CameraResult Cameras::activate(unsigned long now, RoomID prototypeRoomID) {
    if (now - lastUse_ < Config::CAMERA_COOLDOWN_MS) return CameraResult::OnCooldown;
    if (!powerManager_.trySpend(Config::POWER_COST_CAMERA)) return CameraResult::NoPower;

	if (random(100) >= Config::CAMERA_FAIL_CHANCE) {
		switch (prototypeRoomID) {
			case RoomID::Foyer: activateLED(foyerLED_); break;
			case RoomID::Kitchen: activateLED(kitchenLED_); break;
			case RoomID::Office: activateLED(officeLED_); break;
			case RoomID::Living: activateLED(livingRoomLED_); break;
			default: break;
		}
	}

	lastUse_ = now;
	return CameraResult::Success;
}

void Cameras::activateLED(LED& led) {
	led.maxBrightness();
	activeLED_ = &led;
}

void Cameras::update(unsigned long now) {
	if (activeLED_ == nullptr 
		|| now - lastUse_ < LED_LIT_DURATION_MS) return;

	(*activeLED_).turnOff();
	activeLED_ = nullptr;
}

void Cameras::reset() {
	lastUse_ = 0;
	if (activeLED_ != nullptr) {
		(*activeLED_).turnOff();
		activeLED_ = nullptr;
	}
}