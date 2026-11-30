
#include <House.h>
#include <Arduino.h>

namespace {
	const House::Room ROOMS[] = {
		{ 2, { RoomID::Kitchen, RoomID::Office } },
		{ 2, { RoomID::Foyer, RoomID::Living } },
		{ 2, { RoomID::Foyer, RoomID::Living } },
		{ 3, { RoomID::Kitchen, RoomID::Office, RoomID::Bedroom } },
		{ 1, { RoomID::Living } },
		{ 0, {} }
	};
}


const House::Room& House::getRoomFromID(RoomID id) {
	return ROOMS[static_cast<uint8_t>(id)];
}