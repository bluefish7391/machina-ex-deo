
#include <Arduino.h>
#include <config.h>
#include <Prototype.h>
#include <House.h>

Prototype::Prototype() {}

void Prototype::begin(unsigned long now) {
	gameStart_ = now;
	state_ = BehaviorState::Coming;
}

RoomID Prototype::getCurrentRoomID() const {
	return currentRoomID_;
}

void Prototype::setCurrentRoomID(RoomID id) {
	currentRoomID_ = id;
}

void Prototype::update(unsigned long now) {
	switch (state_) {
		case BehaviorState::Coming: updateComing(now); break;
		case BehaviorState::Roaming: updateRoaming(now); break;
		case BehaviorState::Behind: updateBehind(now); break;
		case BehaviorState::Idle: break;
		case BehaviorState::Dead: break;
	}
}

void Prototype::updateComing(unsigned long now) {
	if (now - gameStart_ >= Config::PROTOTYPE_ARRIVAL_MS) {
		currentRoomID_ = RoomID::Foyer;
		state_ = BehaviorState::Roaming;
		lastRoomChange_ = now;
	}
}