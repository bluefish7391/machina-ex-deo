#include <Arduino.h>
#include <QTEManager.h>
#include <config.h>

QTEManager::QTEManager(LCD& lcd, Button& space) : lcd_(lcd), pound_(space) {}

void QTEManager::begin(unsigned long now) {
	lastQTEStart_ = now;
	lastQTEUpdate_ = now;
	lastQTEEnd_ = now;
	lastRoll_ = now;
	state_ = QTEManagerState::Idle;
}

void QTEManager::update(unsigned long now) {
	switch (state_) {
		case QTEManagerState::Idle:
			if (tryStartQTE(now)) {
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
				endQTE(now);
				state_ = QTEManagerState::Idle;
			} else {
				updateQTE(now);
			}
			break;
	}
}

bool QTEManager::tryStartQTE(unsigned long now) {
	unsigned long elapsed = now - lastQTEEnd_;
	bool start = false;

	if (elapsed >= Config::QTE_MAX_PERIOD_MS) {
		start = true;
	} else if (elapsed >= Config::QTE_MIN_PERIOD_MS
	           && now - lastRoll_ >= Config::QTE_ROLL_INTERVAL_MS) {
		lastRoll_ = now;
		start = random(100) < Config::QTE_ROLL_CHANCE;
	}

	if (start) {
		startQTE(now);
		return true;
	} else {
		return false;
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

	lcd_.notify("TAP # ON EACH *", now, QTE_HINT_LIFETIME);
	lcd_.setLine(1, QTEBar_);
}

void QTEManager::updateQTE(unsigned long now) {
	if (pound_.wasPressed()) {
		tapped_ = true;
	}

	if (now - lastQTEUpdate_ >= Config::QTE_FOCUS_MOVE_MS) {
		lastQTEUpdate_ = now;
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
	}
}

void QTEManager::endQTE(unsigned long now) {
	lcd_.clearLine(1);
	lastQTEEnd_ = now;
	if (qteCurrentlySuccessful_) {
		qteCompletedSinceLastCheck_ = true;
	}
}

bool QTEManager::QTEActive() {
	return state_ == QTEManagerState::Active;
}

bool QTEManager::checkQTECompletion() {
	if (qteCompletedSinceLastCheck_) {
		qteCompletedSinceLastCheck_ = false;
		return true;
	} else {
		return false;
	}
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