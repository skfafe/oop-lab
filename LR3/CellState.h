#pragma once
#include <vector>

struct CellState {
	bool passable = true;
	std::vector<int> statuses;
};
