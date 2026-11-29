
#include <config.h>
#include <FlashBeacon.h>

uint8_t FlashBeacon::activate(unsigned long now) {
	if (now - lastUse_ < Config::FLASH_COOLDOWN_MS) return 1;
	if (powerManager_.getPower() < Config::POWER_COST_FLASH) return 2;

	powerManager_.adjustPower(static_cast<int8_t>(-1 * Config::POWER_COST_FLASH));
	led_.setBrightness(160);
	return 0;
}

void FlashBeacon::update(unsigned long now) {
	if (now - lastUse_ >= MAX_BRIGHT_MS) led_.dim();	
}