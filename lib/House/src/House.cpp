
#include <House.h>
#include <Arduino.h>

namespace {
	const House::Room ROOMS[] = {
		{ 1, 2, { {RoomID::Kitchen, 2}, {RoomID::Office, 3} } }, // Foyer
		{ 6, 2, { {RoomID::Foyer, 1}, {RoomID::Living, 4} } }, // Kitchen
		{ 2, 2, { {RoomID::Foyer, 1}, {RoomID::Living, 3} } }, // Office
		{ 3, 3, { {RoomID::Kitchen, 1}, {RoomID::Office, 1}, {RoomID::Bedroom, 15} } }, // Living
		{ 0, 1, { {RoomID::Living, 1} } }, // Bedroom
		{ 0, 0, {} } // None
	};
}

const House::Room& House::getRoomFromID(RoomID id) {
	return ROOMS[static_cast<uint8_t>(id)];
}