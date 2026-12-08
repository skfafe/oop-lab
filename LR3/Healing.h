#pragma once
#include "SelfAbility.h"

class Healing : public SelfAbility {
public:
	Healing();
	const char* getName() const override;
	int getType() const override;
	int getLevel() const override;
	int getCost() const override;
	void upgrade() override;
	bool use(Robot& robot) override;

private:
	int level_;
};
