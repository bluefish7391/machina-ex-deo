#pragma once
#include <Arduino.h>
#include <config.h>
#include <pins.h>
#include <LED.h>
#include <PowerManager.h>
#include <House.h>

enum class CameraResult : uint8_t { Success, NoPower, OnCooldown };

class Cameras {
public:
	Cameras(LED& foyerLED, LED& kitchenLED, 
			LED& officeLED, LED& livingRoomLED, 
			PowerManager& powerManager) 
		: foyerLED_(foyerLED), kitchenLED_(kitchenLED),
		  officeLED_(officeLED), livingRoomLED_(livingRoomLED),
		  powerManager_(powerManager) {}
	
	CameraResult activate(unsigned long now, RoomID prototypeRoomID);
	void update(unsigned long now);
	void reset();

private:
	LED& foyerLED_;
	LED& kitchenLED_;
	LED& officeLED_;
	LED& livingRoomLED_;
	PowerManager& powerManager_;

	static constexpr unsigned long LED_LIT_DURATION_MS = 3000;
	LED* activeLED_ = nullptr;
	unsigned long lastUse_ = 0;

	void activateLED(LED& led);
};