#include "RangeHit.h"
#include "GameField.h"
#include "Robot.h"
#include "Burning.h"
#include <memory>
#include <algorithm>
#include <cstdlib>

RangeHit::RangeHit() : level_(1) {}
const char* RangeHit::getName() const { return "Range hit"; }
int RangeHit::getType() const { return 2; }
int RangeHit::getLevel() const { return level_; }
int RangeHit::getCost() const { return 12; }
void RangeHit::upgrade() { ++level_; }

bool RangeHit::use(Robot& robot, GameField& field, int x, int y) {
	if (!field.isValidPosition(x, y)) return false;
	int rx = field.getRobotX(&robot);
	int ry = field.getRobotY(&robot);
	if (std::max(std::abs(x - rx), std::abs(y - ry)) > 3) return false;
	Robot* target = field.getRobotAt(x, y);
	if (target == nullptr || target == &robot || !target->isAlive()) return false;
	target->takeDamage(20 + (level_ - 1) * 10);
	if (target->isAlive()) target->addStatus(std::make_unique<Burning>(3));
	return true;
}
