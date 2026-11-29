
#include <Arduino.h>

class LED {
public:
	LED(uint8_t pin);
	void dim();
	void setBrightness(uint8_t brightness); 
	uint8_t getBrightness();

private:
	uint8_t pin_;
	uint8_t brightness_;
};