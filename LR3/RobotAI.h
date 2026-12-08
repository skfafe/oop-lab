#pragma once
#include "GameField.h"
#include "Robot.h"
#include "Logger.h"

class RobotAI {
public:
	using Team = std::vector<std::unique_ptr<Robot>>;
	RobotAI(GameField& field, Logger* logger) : field_(field), logger_(logger) {}
	Robot* nearestTarget(Robot& actor, const Team& opponents, Robot* player = nullptr) const;
	void moveTowards(Robot& actor, int x, int y);
	void useEnemyAbility(Robot& enemy, Robot& target);
private:
	GameField& field_;
	Logger* logger_;
};
