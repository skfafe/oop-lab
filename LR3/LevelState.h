#pragma once
#include "CellState.h"
#include "UnitState.h"
#include <vector>

struct LevelState {
	int width = 0, height = 0, playerX = 0, playerY = 0;
	bool moved = false;
	std::vector<CellState> cells;
	std::vector<UnitState> enemies, teammates;
};
