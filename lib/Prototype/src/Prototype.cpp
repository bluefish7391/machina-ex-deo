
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
	currentRoomID_ = pickNextRoom();
	lastRoomChange_ = now;

	if (currentRoomID_ == RoomID::Bedroom) {
		state_ = BehaviorState::Behind;
		appearedBehind_ = now;
	}
}

RoomID Prototype::pickNextRoom() const {
	const House::Room& room = House::getRoomFromID(currentRoomID_);

	uint16_t total = room.stayWeight;
	for (uint8_t i = 0; i < room.connectionCount; i++) {
		total += room.connections[i].weight;
	}
	if (total == 0) return currentRoomID_;

	uint16_t roll = random(total);
	for (uint8_t i = 0; i < room.connectionCount; i++) {
		const House::Connection& c = room.connections[i];
		if (roll < c.weight) return c.room;
		roll -= c.weight;
	}

	return currentRoomID_;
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