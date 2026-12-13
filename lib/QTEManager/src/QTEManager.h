
#pragma once
#include <Arduino.h>
#include <hardwareSpecs.h>
#include <LCD.h>
#include <Button.h>

enum class QTEManagerState : uint8_t {
	Idle,
	Wait,
	Active
};

class QTEManager {
public:
	QTEManager(LCD& lcd, Button& space);
	void begin(unsigned long now);
	void update(unsigned long now);
	bool QTEActive();
	bool checkQTECompletion();

private:
	LCD& lcd_;
	Button& pound_;
	static constexpr uint8_t WIDTH = HardwareSpecs::LCD_WIDTH;
	static constexpr unsigned long QTE_HINT_LIFETIME = 1500;
	static constexpr char BLANK_CHAR = 'o';
	static constexpr char TARGET_CHAR = '*';
	static constexpr char HIT_CHAR = '$';
	static constexpr char MISS_CHAR = 'X';
	static constexpr char FOCUS_CHAR = '#';
	static constexpr uint8_t minTargetIdx_ = 3;

	unsigned long lastQTEEnd_ = 0;
	unsigned long lastRoll_ = 0;

	QTEManagerState state_ = QTEManagerState::Idle;
	unsigned long lastQTEStart_;
	unsigned long lastQTEUpdate_;
	char QTEBar_[WIDTH + 1];
	uint8_t currentBarIdx_ = 0;

	bool onTarget_ = false;
	bool tapped_ = false;
	bool qteCurrentlySuccessful_ = true;
	bool qteCompletedSinceLastCheck_ = false;

	bool tryStartQTE(unsigned long now);
	void startQTE(unsigned long now);
	void updateQTE(unsigned long now);
	void endQTE(unsigned long now);
	void setQTEBar();
};