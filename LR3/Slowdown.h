#pragma once
#include "Status.h"

class Slowdown : public Status {
public:
	explicit Slowdown(int turns = 1, bool fresh = true);
	bool isFresh() const;
	const char* getName() const override;
	int getType() const override;
	int getValue() const override;
	void addValue(int value) override;
	void endTurn(Robot& robot) override;
	bool isFinished() const override;

private:
	int turns_;
	bool newStatus_;
};
