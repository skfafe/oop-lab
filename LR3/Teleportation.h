#pragma once
#include "TargetAbility.h"

class Teleportation : public TargetAbility {
public:
	Teleportation();
	const char* getName() const override;
	int getType() const override;
	int getLevel() const override;
	int getCost() const override;
	void upgrade() override;
	bool use(Robot& robot, GameField& field, int x, int y) override;

private:
	int level_;
};
