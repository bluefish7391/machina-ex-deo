
#include <Arduino.h>

class LED {
public:
	LED(uint8_t pin) : pin_(pin) { pinMode(pin_, OUTPUT); }
	void setBrightness(uint8_t brightness); 

private:
	uint8_t pin_;
};