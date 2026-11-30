
#pragma once
#include <Arduino.h>

enum class RoomID : uint8_t {
	Foyer, Kitchen, Office, Living, Bedroom, None
};

namespace House {
	constexpr uint8_t MAX_ROOMS = 3;

	struct Room {
		uint8_t neighborCount;
		RoomID neighbors[MAX_ROOMS];
	};

	const Room& getRoomFromID(RoomID id);
}