#include "Teleportation.h"
#include "GameField.h"
#include "Robot.h"
#include <algorithm>
#include <cstdlib>

Teleportation::Teleportation() : level_(1) {}
const char* Teleportation::getName() const { return "Teleportation"; }
int Teleportation::getType() const { return 4; }
int Teleportation::getLevel() const { return level_; }
int Teleportation::getCost() const { return std::max(5, 20 - (level_ - 1) * 3); }
void Teleportation::upgrade() { ++level_; }

bool Teleportation::use(Robot& robot, GameField& field, int x, int y) {
	if (!field.isValidPosition(x, y)) return false;
	int rx = field.getRobotX(&robot);
	int ry = field.getRobotY(&robot);
	if (std::max(std::abs(x - rx), std::abs(y - ry)) > 5) return false;
	return field.teleportRobot(&robot, x, y);
}
