
#include <Arduino.h>

class LED {
public:
	LED(uint8_t pin) : pin_(pin) { pinMode(pin_, OUTPUT); }
	void setBrightness(int brightness); 

private:
	uint8_t pin_;
	int brightness_ = 0;
};