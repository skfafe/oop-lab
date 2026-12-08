#pragma once
#include "AreaAbility.h"

class AroundHit : public AreaAbility {
public:
	AroundHit();
	const char* getName() const override;
	int getType() const override;
	int getLevel() const override;
	int getCost() const override;
	void upgrade() override;
	bool use(Robot& robot, GameField& field) override;

private:
	int level_;
};
