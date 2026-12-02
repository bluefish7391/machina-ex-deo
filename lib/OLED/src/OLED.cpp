#include <Adafruit_SSD1306.h>
#include "OLED.h"

void OLED::begin() {
	initialized_ = display_.begin(SSD1306_SWITCHCAPVCC, 0x3C);
	if (!initialized_) return;

	display_.setTextColor(WHITE);
	setTextSize(2);
}

void OLED::setTextSize(uint8_t size) {
	if (!initialized_) return;
	display_.setTextSize(size);
}

void OLED::setMessage(const char* message) {
	if (!initialized_) return;
    strncpy(buffer_, message, MSG_LEN - 1);
    buffer_[MSG_LEN - 1] = '\0';
}

void OLED::update() {
	if (!initialized_) return;
	if (strcmp(current_, buffer_) == 0) return;

	strncpy(current_, buffer_, MSG_LEN);
	display_.clearDisplay();
    display_.setCursor(0, 0);
    display_.print(current_);
    display_.display();
}

void OLED::clear() {
	if (!initialized_) return;
	display_.clearDisplay();
	buffer_[0] = '\0';
	current_[0] = '\0';
}