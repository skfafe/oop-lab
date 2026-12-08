#pragma once

class Robot;

class Status {
public:
	virtual ~Status() = 0;
	virtual const char* getName() const = 0;
	virtual int getType() const = 0;
	virtual int getValue() const = 0;
	virtual void addValue(int value) = 0;
	virtual void endTurn(Robot& robot) = 0;
	virtual bool isFinished() const = 0;
};

inline Status::~Status() {}
