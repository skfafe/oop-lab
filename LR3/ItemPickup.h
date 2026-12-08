#pragma once
#include "Status.h"

class ItemPickup : public Status {
public:
	explicit ItemPickup(int itemType);
	const char* getName() const override;
	int getType() const override;
	int getValue() const override;
	void addValue(int value) override;
	void endTurn(Robot& robot) override;
	bool isFinished() const override;

private:
	int itemType_;
};
