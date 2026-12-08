#pragma once
#include "Rules.h"
#include "RobotState.h"
#include "LevelState.h"
#include <vector>
#include <string>

struct GameState {
	Rules rules;
	bool abilityUsed = false;
	std::string mode;
	int level = 1, limit = 0, viewMode = 0;
	RobotState player;
	std::vector<int> inventory;
	LevelState world;
};
