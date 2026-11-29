#include <Adafruit_SSD1306.h>
#include <OLED.h>

OLED::OLED() : display_(WIDTH, HEIGHT, &Wire, -1) {}

void OLED::begin() {
	initialized_ = display_.begin(SSD1306_SWITCHCAPVCC, 0x3C);
	if (!initialized_) return;

	display_.setTextColor(WHITE);
	setTextSize(2);
}

void OLED::setTextSize(uint8_t size) {
	display_.setTextSize(size);
}

void OLED::render(const char* message) {
    char bounded[MSG_LEN];
    strncpy(bounded, message, MSG_LEN - 1);
    bounded[MSG_LEN - 1] = '\0';

    if (strcmp(bounded, currentMessage_) == 0) return;

    strncpy(currentMessage_, bounded, MSG_LEN);
    display_.clearDisplay();
    display_.setCursor(0, 0);
    display_.print(bounded);
    display_.display();
}

void OLED::clear() {
	display_.clearDisplay();
	display_.display();
	currentMessage_[0] = '\0';
}