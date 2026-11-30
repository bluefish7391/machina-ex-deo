
#pragma once
#include <Arduino.h>
#include <House.h>

enum class BehaviorState : uint8_t {
	Idle, Coming, Roaming, Behind, Dead
};

class Prototype {
public:
	Prototype();
	void begin(unsigned long now);

	RoomID getCurrentRoomID() const;
	void setCurrentRoomID(RoomID id);
	void update(unsigned long now);
	bool isPlayerKilled() const { return killedPlayer_; }

private:
	RoomID currentRoomID_ = RoomID::None;
	BehaviorState state_ = BehaviorState::Idle;
	unsigned long gameStart_ = 0;
	unsigned long lastRoomChange_ = 0;
	unsigned long appearedBehind_ = 0;
	bool killedPlayer_ = false;

	void updateComing(unsigned long now);
	void updateRoaming(unsigned long now);
	void updateBehind(unsigned long now);
};