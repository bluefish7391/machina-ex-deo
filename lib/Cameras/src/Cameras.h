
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
			PowerManager powerManager) 
		: foyerLED_(foyerLED), kitchenLED_(kitchenLED),
		  officeLED_(officeLED), livingRoomLED_(livingRoomLED),
		  powerManager_(powerManager) {}
	
	CameraResult activate(unsigned long now, RoomID prototypeRoomID);
	void update(unsigned long now);

private:
	LED& foyerLED_, kitchenLED_, officeLED_, livingRoomLED_;
	PowerManager& powerManager_;

	unsigned long lastUse_;
	static constexpr unsigned long LED_LIT_DURATION_MS = 3000;
	LED* activeLED_ = nullptr;

	void activateLED(LED& led);
};