
#pragma once
#include <Arduino.h>

enum class RoomID : uint8_t {
	Foyer, Kitchen, Office, Living, Bedroom, None
};

namespace House {
	constexpr uint8_t MAX_CONNECTIONS = 3;

	struct Connection {
		RoomID room;
		uint8_t weight;
	};

	struct Room {
		uint8_t stayWeight;
		uint8_t connectionCount;
		Connection connections[MAX_CONNECTIONS];
	};

	const Room& getRoomFromID(RoomID id);
}