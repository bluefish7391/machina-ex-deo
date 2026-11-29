
#include <config.h>
#include <FlashBeacon.h>

FlashResult FlashBeacon::activate(unsigned long now) {
    if (now - lastUse_ < Config::FLASH_COOLDOWN_MS) return FlashResult::OnCooldown;
    if (powerManager_.getPower() < Config::POWER_COST_FLASH) return FlashResult::NoPower;

    powerManager_.adjustPower(
        static_cast<int8_t>(-Config::POWER_COST_FLASH));

    lastUse_ = now;
    lastDim_ = now;
    active_ = true;
    led_.maxBrightness();
    return FlashResult::Success;
}

void FlashBeacon::update(unsigned long now) {
    if (!active_) return;

    unsigned long elapsed = now - lastUse_;
    if (elapsed < MAX_BRIGHT_MS) return;
    if (now - lastDim_ < DIM_INTERVAL_MS) return;

    lastDim_ = now;
    led_.dim();

    if (led_.getBrightness() == 0) {
        active_ = false;
    }
}

void FlashBeacon::reset() {
	active_ = false;
	led_.turnOff();
}