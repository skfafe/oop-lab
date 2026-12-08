#pragma once
#include "Ability.h"

class Robot;

class SelfAbility : public Ability {
public:
	AbilityTarget getTargetType() const final { return AbilityTarget::Self; }
	virtual bool use(Robot& robot) = 0;
};
