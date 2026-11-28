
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
	switch (type) {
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
	oled_.render(activeLines_[currentLineIndex_]);
}

void Ending::update(unsigned long now) {
	if (now - lastUpdate_ < Config::ENDING_UPDATE_INTERVAL_MS) {
		return;
	}

	currentLineIndex_ = (currentLineIndex_ + 1) % activeLineCount_;
	lastUpdate_ = now;
	oled_.render(activeLines_[currentLineIndex_]);
}