#include "Burning.h"
#include "Robot.h"
#include <algorithm>

Burning::Burning(int turns) : turns_(std::max(1, turns)) {}
const char* Burning::getName() const { return "Burning"; }
int Burning::getType() const { return 3; }
int Burning::getValue() const { return turns_; }
void Burning::addValue(int value) { turns_ += value; }
void Burning::endTurn(Robot& robot) {
	robot.takeDamage(5);
	--turns_;
}

bool Burning::isFinished() const { return turns_ <= 0; }
