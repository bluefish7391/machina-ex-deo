
#include <Arduino.h>
#include <config.h>
#include <Prototype.h>
#include <House.h>

Prototype::Prototype() {}

void Prototype::begin(unsigned long now) {
	state_ = BehaviorState::Coming;
	currentRoomID_ = RoomID::None;
	killedPlayer_ = false;
	lossType_ = PrototypeLossType::None;
	playerHeadTurning_ = false;
	gameStart_ = now;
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

void Prototype::updateRoaming(unsigned long now) {
	if (now - lastRoomChange_ < Config::PROTOTYPE_MOVE_MS) return;

	const House::Room& currentRoom = House::getRoomFromID(currentRoomID_);
	currentRoomID_ = currentRoom.neighbors[random(currentRoom.neighborCount)];
	lastRoomChange_ = now;

	if (currentRoomID_ == RoomID::Bedroom) {
		state_ = BehaviorState::Behind;
		appearedBehind_ = now;
	}
}

void Prototype::updateBehind(unsigned long now) {
	if (now - appearedBehind_ >= Config::PROTOTYPE_HEAD_TURN_GRACE_MS
		&& playerHeadTurning_) {
		killedPlayer_ = true;
		lossType_ = PrototypeLossType::TurnedHead;
		state_ = BehaviorState::Idle;
		return;
	}

	if (now - appearedBehind_ >= Config::PROTOTYPE_KILL_TIME_MS) {
		killedPlayer_ = true;
		lossType_ = PrototypeLossType::FailedFlash;
		state_ = BehaviorState::Idle;
	}
}

void Prototype::notifyHeadTurn(bool headTurn) {
	playerHeadTurning_ = headTurn;
}

void Prototype::getFlashed(unsigned long now) {
	if (state_ == BehaviorState::Behind) {
		currentRoomID_ = RoomID::Foyer;
		lastRoomChange_ = now;

		state_ = BehaviorState::Roaming;
	}
}

void Prototype::die() {
	state_ = BehaviorState::Dead;
}