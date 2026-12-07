
#include <Arduino.h>
#include <Ending.h>
#include <config.h>

namespace {
	constexpr const char* WIN[] = {
		"Dr. Geoffrey Kant\nsurvived a traumatic\nexperience.",
		"Dr. Kant personally\nexpunged all records\nof Project Golem.",
		"His interns are\nconfused!"
	};

	constexpr const char* LOSS[] = {
		"Dr. Geoffrey Kant,\nage 39, was recovered\ndeceased.",
		"His family requested\na closed-casket\nfuneral.",
		"His interns miss him!"
	};
}

void Ending::startEnding(EndingType type, unsigned long now) {
	endingType_ = type;
	endingState_ = EndingState::Cutscene;

	if (endingType_ == EndingType::Loss) startJumpscare(now);
	else startAuthorization(now);
}

void Ending::startJumpscare(unsigned long now) {

}

void Ending::startAuthorization(unsigned long now) {
	
}

void Ending::startEndMessage(unsigned long now) {
	switch (endingType_) {
		case EndingType::Win:
			activeLines_ = WIN;
			activeLineCount_ = sizeof(WIN) / sizeof(WIN[0]);
			break;
		case EndingType::Loss:
			activeLines_ = LOSS;
			activeLineCount_ = sizeof(LOSS) / sizeof(LOSS[0]);
			break;
	}

	currentLineIndex_ = 0;
	lastUpdate_ = now;
	oled_.setTextSize(1);
}

void Ending::update(unsigned long now) {
	switch (endingState_) {
		case EndingState::None: break;
		case EndingState::Cutscene: updateCutscene(now); break;
		case EndingState::Message: updateEndMessage(now); break;
	}
}

void Ending::updateEndMessage(unsigned long now) {
	if (now - lastUpdate_ < Config::ENDING_UPDATE_INTERVAL_MS) {
		return;
	}

	oled_.setMessage(activeLines_[currentLineIndex_]);
	currentLineIndex_ = (currentLineIndex_ + 1) % activeLineCount_;
	lastUpdate_ = now;
}