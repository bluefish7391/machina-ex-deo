
#pragma once
#include <Arduino.h>
#include <House.h>

enum class BehaviorState : uint8_t {
	Idle, Coming, Roaming, Behind, Dead
};

enum class PrototypeLossType : uint8_t {
	None, TurnedHead, FailedFlash
};

class Prototype {
public:
	Prototype();
	void begin(unsigned long now);

	RoomID getCurrentRoomID() const { return currentRoomID_; }
	bool killedPlayer() const { return killedPlayer_; }
	PrototypeLossType getLossType() const { return lossType_; }
	void notifyHeadTurn(bool headTurn);
	void update(unsigned long now);
	void getFlashed(unsigned long now);
	void die();

private:
	RoomID currentRoomID_ = RoomID::None;
	BehaviorState state_ = BehaviorState::Idle;
	unsigned long gameStart_ = 0;
	unsigned long lastRoomChange_ = 0;
	unsigned long appearedBehind_ = 0;
	bool playerHeadTurning_ = false;
	bool killedPlayer_ = false;
	PrototypeLossType lossType_ = PrototypeLossType::None;

	void updateComing(unsigned long now);
	void updateRoaming(unsigned long now);
	void updateBehind(unsigned long now);
	RoomID pickNextRoom() const;
};