#pragma once
#include "RandomLevelGenerator.h"
#include "GameState.h"
#include <string>

class FixedLevelGenerator {
public:
	explicit FixedLevelGenerator(std::string file = "fixed_levels.txt");
	LevelState generate(int number) const;
	static constexpr const char* mode() { return "fixed"; }
private:
	std::string file_;
};
