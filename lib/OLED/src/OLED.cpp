#include <Adafruit_SSD1306.h>
#include <hardwareSpecs.h>
#include "OLED.h"

void OLED::begin() {
	initialized_ = display_.begin(SSD1306_SWITCHCAPVCC, 0x3C);
	if (!initialized_) return;

	display_.setTextColor(WHITE);
	setTextSize(2);
}

void OLED::setTextSize(uint8_t size) {
	display_.setTextSize(size);
}

void OLED::setMessage(const char* message) {
    strncpy(buffer_, message, MSG_LEN - 1);
    buffer_[MSG_LEN - 1] = '\0';
}

void OLED::update() {
	display_.clearDisplay();
    display_.setCursor(0, 0);
    display_.print(buffer_);
    display_.display();
}

void OLED::clear() {
	display_.clearDisplay();
	display_.display();
	buffer_[0] = '\0';
}