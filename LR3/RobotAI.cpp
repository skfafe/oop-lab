#include "RobotAI.h"
#include "Ability.h"
#include "Random.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <limits>

Robot* RobotAI::nearestTarget(Robot& actor, const Team& opponents, Robot* player) const {
	const int x = field_.getRobotX(&actor), y = field_.getRobotY(&actor);
	Robot* best = player && player->isAlive() ? player : nullptr;
	int bestDistance = std::numeric_limits<int>::max();
	if (best)
		bestDistance = std::abs(field_.getRobotX(best) - x) + std::abs(field_.getRobotY(best) - y);
	for (const auto& opponent : opponents) {
		if (!opponent->isAlive()) continue;
		int distance = std::abs(field_.getRobotX(opponent.get()) - x) + std::abs(field_.getRobotY(opponent.get()) - y);
		if (distance < bestDistance) {
			best = opponent.get();
			bestDistance = distance;
		}
	}
	return best;
}

void RobotAI::moveTowards(Robot& actor, int targetX, int targetY) {
	if (!actor.isAlive() || !actor.canMove()) return;
	const int x = field_.getRobotX(&actor), y = field_.getRobotY(&actor);
	int dx = (targetX > x) - (targetX < x), dy = (targetY > y) - (targetY < y);
	if (dx && field_.moveRobot(&actor, x + dx, y)) return;
	if (dy && field_.moveRobot(&actor, x, y + dy)) return;
	if (!dx && !dy) return;
	int direction = Random::intInRange(0, 3);
	field_.moveRobot(&actor, x + (direction == 3) - (direction == 2),
		y + (direction == 1) - (direction == 0));
}

void RobotAI::useEnemyAbility(Robot& enemy, Robot& target) {
	Ability* ability = enemy.getAbility(0);
	if (!ability) return;
	if (ability->getTargetType() == AbilityTarget::Self) {
		if (enemy.getHealth() < enemy.getMaxHealth() && enemy.useAbility(0) && logger_)
			logger_->write(Event::Game, enemy.getName() + " used Healing on self");
	} else if (ability->getTargetType() == AbilityTarget::Position) {
		int x = field_.getRobotX(&enemy), y = field_.getRobotY(&enemy);
		int tx = field_.getRobotX(&target), ty = field_.getRobotY(&target);
		if (std::max(std::abs(tx - x), std::abs(ty - y)) <= 1) return;
		int bestX = x, bestY = y, best = std::abs(tx - x) + std::abs(ty - y);
		for (int dx = -5; dx <= 5; ++dx)
			for (int dy = -5; dy <= 5; ++dy) {
				int nx = x + dx, ny = y + dy;
				if (!field_.isPassable(nx, ny) || field_.isCellOccupied(nx, ny)) continue;
				int distance = std::abs(tx - nx) + std::abs(ty - ny);
				if (distance < best) {
					best = distance;
					bestX = nx;
					bestY = ny;
				}
			}
		if ((bestX != x || bestY != y) && enemy.useAbility(0, field_, bestX, bestY) && logger_)
			logger_->write(Event::Game, enemy.getName() + " used Teleportation");
	}
}
