#pragma once
#include "Status.h"

class Overload : public Status {
public:
	Overload();
	const char* getName() const override;
	int getType() const override;
	int getValue() const override;
	void addValue(int value) override;
	void endTurn(Robot& robot) override;
	bool isFinished() const override;

private:
	bool active_;
};
