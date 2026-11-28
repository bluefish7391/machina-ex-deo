#include <Arduino.h>
#include <QTEManager.h>
#include <config.h>

QTEManager::QTEManager(LCD& lcd, Button& space) : lcd_(lcd), space_(space) {}

void QTEManager::begin(unsigned long now) {
	lastQTEStart_ = now;
	lastQTEUpdate_ = now;
	state_ = QTEManagerState::Idle;
}

void QTEManager::update(unsigned long now) {
	switch (state_) {
		case QTEManagerState::Idle:
			if (now - lastQTEStart_ >= Config::QTE_PERIOD_MS) {
				startQTE(now);
				state_ = QTEManagerState::Wait;
			}
			break;
		case QTEManagerState::Wait:
			if (now - lastQTEStart_ >= Config::QTE_WAIT_MS) {
				lastQTEUpdate_ = now;
				state_ = QTEManagerState::Active;
			}
			break;
		case QTEManagerState::Active:
			if (currentBarIdx_ == WIDTH) {
				endQTE();
				state_ = QTEManagerState::Idle;
			} else {
				updateQTE(now);
			}
			break;
	}
}

void QTEManager::startQTE(unsigned long now) {
	lastQTEStart_ = now;
	lastQTEUpdate_ = now;

	setQTEBar();
	uint8_t target1 = random(minTargetIdx_, WIDTH);
	uint8_t target2 = random(minTargetIdx_, WIDTH - 1);
	if (target2 >= target1) {
		target2++;
	}

	QTEBar_[target1] = TARGET_CHAR;
	QTEBar_[target2] = TARGET_CHAR;
	QTEBar_[currentBarIdx_] = FOCUS_CHAR;
	qteCurrentlySuccessful_ = true;

	lcd_.setLine(0, "TAP # ON EACH *");
	lcd_.setLine(1, QTEBar_);
	lcd_.update();
}

void QTEManager::updateQTE(unsigned long now) {
	if (space_.wasPressed()) {
		tapped_ = true;
	}

	if (now - lastQTEUpdate_ >= Config::QTE_FOCUS_MOVE_MS) {
		if (tapped_ != onTarget_) {
			QTEBar_[currentBarIdx_] = MISS_CHAR;
			qteCurrentlySuccessful_ = false;
		} else if (tapped_ && onTarget_) {
			QTEBar_[currentBarIdx_] = HIT_CHAR;
		} else {
			QTEBar_[currentBarIdx_] = BLANK_CHAR;
		}

		tapped_ = false;
		currentBarIdx_++;
		if (currentBarIdx_ < WIDTH) {
			onTarget_ = (QTEBar_[currentBarIdx_] == TARGET_CHAR);
			QTEBar_[currentBarIdx_] = FOCUS_CHAR;
		}

		lcd_.setLine(1, QTEBar_);
		lcd_.update();
	}
}

void QTEManager::endQTE() {
	lcd_.setLine(0, "");
	lcd_.setLine(1, "");
	lcd_.update();

	if (qteCurrentlySuccessful_) {
		powerToCollect_ = Config::QTE_REWARD;
	}
}

bool QTEManager::QTEActive() {
	return state_ == QTEManagerState::Active;
}

uint8_t QTEManager::collectPower() {
	uint8_t power = powerToCollect_;
	powerToCollect_ = 0;
	return power;
}

void QTEManager::setQTEBar() {
	currentBarIdx_ = 0;
	tapped_ = false;
	onTarget_ = false;

	for (uint8_t i = 0; i < WIDTH; i++) {
		QTEBar_[i] = BLANK_CHAR;
	}
	QTEBar_[WIDTH] = '\0';
}