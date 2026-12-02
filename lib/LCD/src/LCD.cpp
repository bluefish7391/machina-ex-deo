#include <LCD.h>
#include <pins.h>
#include <config.h>

LCD::LCD(uint8_t rs, uint8_t en, uint8_t d4,
		uint8_t d5, uint8_t d6, uint8_t d7) 
		: lcd_(rs, en, d4, d5, d6, d7) {}

void LCD::begin() {
	lcd_.begin(COLS, ROWS);
	lcd_.clear();
	lcd_.display();
}

void LCD::setLine(uint8_t lineNum, const char* line) {
	if (lineNum == NOTIFICATION_ROW) notificationActive_ = false;

	char padded[COLS + 1];
	memset(padded, ' ', COLS);
	padded[COLS] = '\0';

	uint8_t length = strnlen(line, COLS);
	memcpy(padded, line, length);
	strncpy(buffer_[lineNum], padded, COLS + 1);
}

void LCD::update(unsigned long now) {
	if (notificationActive_ 
		&& now - lastNotificationDisplayed_ >= notificationLifetime_) {
		setLine(NOTIFICATION_ROW, "");
		notificationActive_ = false;
	}

	for (uint8_t i = 0; i < ROWS; i++) {
		if (strcmp(currentMessage_[i], buffer_[i]) != 0) {
			strncpy(currentMessage_[i], buffer_[i], COLS + 1);
			lcd_.setCursor(0, i);
			lcd_.print(currentMessage_[i]);
		}
	}

	lcd_.display();
}

void LCD::notify(const char* message, unsigned long now) { 
	notify(message, now, Config::DEFAULT_NOTIFICATION_LIFETIME); 
}
void LCD::notify(const char* message, unsigned long now, unsigned long lifetime) {
	if (message == nullptr) return;
	setLine(NOTIFICATION_ROW, message);
	notificationActive_ = true;
	lastNotificationDisplayed_ = now;
	notificationLifetime_ = lifetime;
}

void LCD::clearLine(uint8_t lineNum) {
	setLine(lineNum, "");
}

void LCD::clear() {
	for (uint8_t i = 0; i < HardwareSpecs::LCD_HEIGHT; i++) {
		clearLine(i);
	}
}