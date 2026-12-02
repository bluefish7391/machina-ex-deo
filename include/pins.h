#pragma once
#include <Arduino.h>

namespace Pins {
	// OLED
	constexpr uint8_t OLED_SDA = 20;
	constexpr uint8_t OLED_SCL = 21;

	// LCD
	constexpr uint8_t LCD_RS = 22;
    constexpr uint8_t LCD_EN = 23;
    constexpr uint8_t LCD_D4 = 24;
    constexpr uint8_t LCD_D5 = 25;
    constexpr uint8_t LCD_D6 = 26;
    constexpr uint8_t LCD_D7 = 27;

	// Buttons
	constexpr uint8_t POUND = 30;
	constexpr uint8_t ONE = 31;
	constexpr uint8_t TWO = 32;
	constexpr uint8_t THREE = 33;

	// LEDs
	constexpr uint8_t FLASH_LED = 5;
	constexpr uint8_t CAMERA_FOYER_LED = 10;
	constexpr uint8_t CAMERA_KITCHEN_LED = 11;
	constexpr uint8_t CAMERA_OFFICE_LED = 12;
	constexpr uint8_t CAMERA_LIVING_ROOM_LED = 13;

	// Proximity Sensor
	constexpr uint8_t PROXIMITY_SERVO = 6;

	// Other
	constexpr uint8_t RANDOM_SOURCE = A0;
}