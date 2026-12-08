#include "Healing.h"
#include "Robot.h"
#include "Shield.h"
#include <memory>

Healing::Healing() : level_(1) {}
const char* Healing::getName() const { return "Healing"; }
int Healing::getType() const { return 3; }
int Healing::getLevel() const { return level_; }
int Healing::getCost() const { return 10; }
void Healing::upgrade() { ++level_; }

bool Healing::use(Robot& robot) {
	int heal = 20 + (level_ - 1) * 10;
	int excess = robot.getHealth() + heal - robot.getMaxHealth();
	robot.setHealth(robot.getHealth() + heal);
	if (excess > 0) robot.addStatus(std::make_unique<Shield>(excess));
	return true;
}
