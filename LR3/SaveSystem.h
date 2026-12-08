#pragma once
#include "GameState.h"
#include <string>
#include <iosfwd>

class SaveSystem {
public:
	void save(const GameState& state, const std::string& filename);
	GameState load(const std::string& filename);
private:
	int checkRange(std::istream& in, int lo, int hi);
	void writeRobot(std::ostream& out, const RobotState& robot);
	RobotState readRobot(std::istream& in);
	void writeUnit(std::ostream& out, const UnitState& unit);
	UnitState readUnit(std::istream& in);
	void writeState(std::ostream& out, const GameState& snapshot);
	GameState readState(std::istream& in);
};
