#pragma once
#include <Arduino.h>

namespace Config {
	//===============================================
	// General Power
	//===============================================
	constexpr uint8_t POWER_TO_WIN = 20;
	constexpr uint8_t POWER_START = 5;
	constexpr uint8_t PASSIVE_POWER_GEN_REWARD = 1;
	constexpr uint8_t POWER_COST_CAMERA = 1;
	constexpr uint8_t POWER_COST_PROXIMITY = 1;
	constexpr uint8_t POWER_COST_FLASH = 2;

	//===============================================
	//QTE
	//===============================================
	constexpr uint8_t QTE_TAPS = 2;
	constexpr uint8_t QTE_REWARD = 1;
	constexpr unsigned long PASSIVE_POWER_GEN_MS = 20000;
	constexpr unsigned long QTE_PERIOD_MS = 20000;
	constexpr unsigned long QTE_MIN_PERIOD_MS = 17000;
	constexpr unsigned long QTE_MAX_PERIOD_MS = 30000;
	constexpr unsigned long QTE_ROLL_INTERVAL_MS = 1000;
	constexpr uint8_t QTE_ROLL_CHANCE = 7;

	constexpr unsigned long QTE_WAIT_MS = 500;
	constexpr unsigned long QTE_FOCUS_MOVE_MS = 200;

	//===============================================
	//Prototype
	//===============================================
	constexpr unsigned long PROTOTYPE_ARRIVAL_MS = 5000;
	constexpr unsigned long PROTOTYPE_MOVE_MS = 8000;
	constexpr unsigned long PROTOTYPE_KILL_TIME_MS = 20000;
	constexpr unsigned long PROTOTYPE_HEAD_TURN_GRACE_MS = 100;

	//===============================================
	//Deterrence
	//===============================================
	constexpr unsigned long FLASH_COOLDOWN_MS = 15000;
	constexpr unsigned long PROXIMITY_COST_INTERVAL_MS = 3000;
	constexpr unsigned long PROXIMITY_WRITE_INTERVAL_MS = 1000;
	constexpr unsigned long CAMERA_COOLDOWN_MS = 20000;
	constexpr uint8_t CAMERA_FAIL_CHANCE = 10;

	//===============================================
	//Gyroscope
	//===============================================
	constexpr int16_t THRESHOLD_DEG_PER_SEC = 20;
	constexpr int16_t ROTATION_CONVERSION_FACTOR = 131;
	constexpr unsigned long ROTATION_CHECK_INTERVAL_MS = 50;

	//===============================================
	//Text Displays
	//===============================================
	constexpr unsigned long DEFAULT_NOTIFICATION_LIFETIME = 4000;
	constexpr unsigned long ENDING_UPDATE_INTERVAL_MS = 4000;

	//===============================================
	//Cutscenes
	//===============================================
	constexpr unsigned long INTRO_LENGTH_MS = 126000;
	constexpr unsigned long JUMPSCARE_LENGTH_MS = 2500;
}