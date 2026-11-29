
#include <Arduino.h>
#include <LED.h>
#include <PowerManager.h>

class FlashBeacon {
public:
	FlashBeacon(LED& led, PowerManager& powerManager) 
		: led_(led), powerManager_(powerManager) {}
	uint8_t activate(unsigned long now);
	void update(unsigned long now);

private:
	LED& led_;
	PowerManager& powerManager_;
	
	static constexpr unsigned long MAX_BRIGHT_MS = 1000;
    static constexpr unsigned long DIM_INTERVAL_MS = 50;

    unsigned long lastUse_ = 0;
    unsigned long lastDim_ = 0;
    bool active_ = false;
};