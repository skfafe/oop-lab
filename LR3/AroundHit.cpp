#include "AroundHit.h"
#include "GameField.h"
#include "Robot.h"
#include "Overload.h"
#include <memory>

AroundHit::AroundHit() : level_(1) {}
const char* AroundHit::getName() const { return "Around hit"; }
int AroundHit::getType() const { return 1; }
int AroundHit::getLevel() const { return level_; }
int AroundHit::getCost() const { return 15; }
void AroundHit::upgrade() { ++level_; }

bool AroundHit::use(Robot& robot, GameField& field) {
	int x = field.getRobotX(&robot);
	int y = field.getRobotY(&robot);
	std::vector<Robot*> targets = field.getRobotsInRange(x, y, level_);
	bool hit = false;
	for (Robot* target : targets) {
		if (target != &robot && target->isAlive()) {
			target->takeDamage(robot.getAttack());
			if (target->isAlive()) target->addStatus(std::make_unique<Overload>());
			hit = true;
		}
	}
	return hit;
}
