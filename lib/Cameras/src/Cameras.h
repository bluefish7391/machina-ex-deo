
#include <Arduino.h>
#include <config.h>
#include <pins.h>
#include <LED.h>
#include <PowerManager.h>

class Cameras {
public:
	Cameras(LED& foyerLED, LED& kitchenLED, 
			LED& officeLED, LED& livingRoomLED, 
			PowerManager powerManager) 
		: foyerLED_(foyerLED), kitchenLED_(kitchenLED),
		  officeLED_(officeLED), livingRoomLED_(livingRoomLED),
		  powerManager_(powerManager) {};

private:
	LED& foyerLED_, kitchenLED_, officeLED_, livingRoomLED_;
	PowerManager& powerManager_;
};