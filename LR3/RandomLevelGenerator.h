#pragma once
#include "GameState.h"

class RandomLevelGenerator {
public:
	LevelState generate(int number) const;
	static constexpr const char* mode() { return "random"; }
};
