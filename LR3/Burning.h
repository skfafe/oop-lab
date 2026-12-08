#pragma once
#include "Status.h"

class Burning : public Status {
public:
	explicit Burning(int turns);
	const char* getName() const override;
	int getType() const override;
	int getValue() const override;
	void addValue(int value) override;
	void endTurn(Robot& robot) override;
	bool isFinished() const override;

private:
	int turns_;
};
