#pragma once
#include "Status.h"

class Shield : public Status {
public:
	explicit Shield(int protection);
	const char* getName() const override;
	int getType() const override;
	int getValue() const override;
	void addValue(int value) override;
	void endTurn(Robot& robot) override;
	bool isFinished() const override;

private:
	int protection_;
};
