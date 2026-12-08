#include "Cell.h"
#include "Random.h"

Cell::Cell() : passable_(true) {}
Cell::~Cell() = default;

bool Cell::isPassable() const { return passable_; }

void Cell::setPassable(bool value) {
	passable_ = value;
	if (!value) statuses_.clear();
}

void Cell::addStatus(int type) {
	if (passable_ && type >= 1 && type <= 5 && statuses_.size() < 2) {
		statuses_.push_back(type);
	}
}

int Cell::getStatusCount() const { return static_cast<int>(statuses_.size()); }
const std::vector<int>& Cell::getStatuses() const { return statuses_; }

int Cell::takeRandomStatus() {
	if (statuses_.empty()) return 0;
	int index = Random::intInRange(0, static_cast<int>(statuses_.size()) - 1);
	int type = statuses_[index];
	statuses_.erase(statuses_.begin() + index);
	return type;
}
