
#pragma once
#include <Arduino.h>
#include <House.h>

enum class BehaviorState : uint8_t {
	Coming, Roaming, Behind, Idle, Dead
};

class Prototype {
public:
	Prototype();
	void begin();

	RoomID getCurrentRoomID() const;
	void setCurrentRoomID(RoomID id);
	void update(unsigned long now);

private:
	RoomID currentRoomID_ = RoomID::None;
	BehaviorState state_ = BehaviorState::Coming;
	unsigned long lastRoomChange_ = 0;

	void updateComing(unsigned long now);
	void updateRoaming(unsigned long now);
	void updateBehind(unsigned long now);
};