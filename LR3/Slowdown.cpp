#include "Slowdown.h"
#include <algorithm>

Slowdown::Slowdown(int turns, bool fresh) : turns_(std::max(1, turns)), newStatus_(fresh) {}
bool Slowdown::isFresh() const { return newStatus_; }
const char* Slowdown::getName() const { return "Slowdown"; }
int Slowdown::getType() const { return 1; }
int Slowdown::getValue() const { return turns_; }
void Slowdown::addValue(int value) {
	turns_ += value;
	if (value > 0) newStatus_ = true;
}

void Slowdown::endTurn(Robot&) {
	if (newStatus_) newStatus_ = false;
	else --turns_;
}

bool Slowdown::isFinished() const { return turns_ <= 0; }
