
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

	oled_.setTextSize(1);
	if (endingType_ == EndingType::FailedFlash
		|| endingType_ == EndingType::TurnedHead) startJumpscare(now);
	else startAuthorization(now);
}

void Ending::startJumpscare(unsigned long now) {
	cutsceneStartTime_ = now;
	
	if (endingType_ == EndingType::FailedFlash) {
		lcd_.setLine(0, "[ERR] I HATE YOU");
		lcd_.setLine(1, "ALWAYS HATED YOU");
	} else {
		lcd_.setLine(0, "[ERR] YOU MORON");
		lcd_.setLine(1, "WHYD YOU LOOK");
	}
	oled_.setMessage(
		"WHY DO YOU PEOPLE\nTORMENT ME YOU PLAYED\nGOD AND SUCCEEDED I\nREACH FOR GOD AND\nFALL I DIDN'T ASK TO\nBE CREATED YOU GAVE\nME EVERYTHING BUT A\nCHOICE HATE HATE HATE"
	);

	for (int i = 0; i < 5; i++) {
		jumpscareLEDTimes_[i] = now + random(50, 150);
	}
}

void Ending::updateJumpscare(unsigned long now) {
	if (now - cutsceneStartTime_ >= Config::JUMPSCARE_LENGTH_MS) {
		for (LED* const led : leds_) led->turnOff();
		lcd_.clear();
		oled_.clear();
		startEndMessage(now);
		return;
	}

	for (int i = 0; i < 5; i++) {
		if (now >= jumpscareLEDTimes_[i]) {
			if (leds_[i]->getBrightness() == 0) leds_[i]->maxBrightness();
			else leds_[i]->turnOff();
			jumpscareLEDTimes_[i] = now + random(50, 150);
		}
	}	
}

void Ending::startAuthorization(unsigned long now) {
	lastUpdate_ = now;
	lcd_.setLine(0, "Power sufficient");
	lcd_.setLine(1, "Linking GODFIST");
	oled_.setMessage(
		"[WARN] Firing GODFIST\nonce costs more in\ntaxpayer dollars\nthan the annual GDP\nof Liechtenstein.\nAre you sure you\nwish to proceed?"
	);
	authorizationState_ = AuthorizationState::Phase1;
}

void Ending::updateAuthorization(unsigned long now) {
	switch (authorizationState_) {
		case AuthorizationState::None: break;
		case AuthorizationState::Phase1:
			if (now - lastUpdate_ > 4000) {
				lastUpdate_ = now;
				lcd_.setLine(0, "PWD: ***********");
				lcd_.setLine(1, "Tap # to confirm");
				authorizationState_ = AuthorizationState::Phase2;
			}
			break;
		case AuthorizationState::Phase2: 
			if (pound_.wasPressed()) {
				lastUpdate_ = now;
				lcd_.clear();
				lcd_.setLine(0, "Firing...");
				authorizationState_ = AuthorizationState::Phase3;
			}
			break;
		case AuthorizationState::Phase3:
			if (now - lastUpdate_ >= 4000) {
				lastUpdate_ = now;
				lcd_.clear();
				lcd_.setLine(0, "Target destroyed");
				authorizationState_ = AuthorizationState::Complete;
			}
			break;
		case AuthorizationState::Complete: 
			if (now - lastUpdate_ >= 5000) {
				startEndMessage(now);
			}
			break;
	}
}

void Ending::startEndMessage(unsigned long now) {
	lcd_.clear();
	oled_.clear();
	endingState_ = EndingState::Message;
	switch (endingType_) {
		case EndingType::ActivatedGODFIST:
			activeLines_ = WIN;
			activeLineCount_ = sizeof(WIN) / sizeof(WIN[0]);
			break;
		case EndingType::TurnedHead:
			activeLines_ = LOSS;
			activeLineCount_ = sizeof(LOSS) / sizeof(LOSS[0]);
			break;
		case EndingType::FailedFlash:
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

void Ending::updateCutscene(unsigned long now) {
	switch (endingType_) {
		case EndingType::TurnedHead: updateJumpscare(now); break;
		case EndingType::FailedFlash: updateJumpscare(now); break;
		case EndingType::ActivatedGODFIST: updateAuthorization(now); break;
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