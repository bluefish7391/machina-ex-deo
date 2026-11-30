
#include <Arduino.h>
#include <Prototype.h>
#include <House.h>

Prototype::Prototype() {}

void Prototype::begin() {}

RoomID Prototype::getCurrentRoomID() const {
	return currentRoomID_;
}

void Prototype::setCurrentRoomID(RoomID id) {
	currentRoomID_ = id;
}