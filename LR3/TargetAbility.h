#pragma once
#include "Ability.h"

class Robot;
class GameField;

class TargetAbility : public Ability {
public:
	AbilityTarget getTargetType() const final { return AbilityTarget::Position; }
	virtual bool use(Robot& robot, GameField& field, int x, int y) = 0;
};
