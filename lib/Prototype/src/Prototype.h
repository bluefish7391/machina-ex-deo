
#pragma once
#include <Arduino.h>
#include <House.h>

class Prototype {
public:
	Prototype();
	void begin();
	RoomID getCurrentRoomID() const;
	void setCurrentRoomID(RoomID id);

private:
	RoomID currentRoomID_ = RoomID::None;
};