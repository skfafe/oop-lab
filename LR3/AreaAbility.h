#pragma once
#include "Ability.h"

class Robot;
class GameField;

class AreaAbility : public Ability {
public:
	AbilityTarget getTargetType() const final { return AbilityTarget::Area; }
	virtual bool use(Robot& robot, GameField& field) = 0;
};
