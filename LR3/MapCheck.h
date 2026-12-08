#pragma once
#include "LevelState.h"
#include <queue>
#include <stdexcept>
#include <utility>

class MapCheck {
public:
	int cellIndex(const LevelState& snapshot, int x, int y) { return y * snapshot.width + x; }
	void validateConnectivity(const LevelState& snapshot) {
		if (snapshot.width < 1 || snapshot.width > 30 || snapshot.height < 1 || snapshot.height > 30 ||
			snapshot.cells.size() != static_cast<std::size_t>(snapshot.width * snapshot.height) ||
			snapshot.playerX < 0 || snapshot.playerX >= snapshot.width ||
			snapshot.playerY < 0 || snapshot.playerY >= snapshot.height)
			throw std::invalid_argument("Invalid map");
		std::vector<bool> reached(snapshot.cells.size(), false);
		std::queue<std::pair<int, int>> pending;
		pending.push({snapshot.playerX, snapshot.playerY});
		reached[cellIndex(snapshot, snapshot.playerX, snapshot.playerY)] = true;
		const std::pair<int, int> directions[] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
		while (!pending.empty()) {
			auto [x, y] = pending.front();
			pending.pop();
			for (auto [dx, dy] : directions) {
				int nx = x + dx, ny = y + dy;
				if (nx < 0 || ny < 0 || nx >= snapshot.width || ny >= snapshot.height)
					continue;
				int i = cellIndex(snapshot, nx, ny);
				if (reached[i] || !snapshot.cells[i].passable) continue;
				reached[i] = true;
				pending.push({nx, ny});
			}
		}
		for (std::size_t i = 0; i < reached.size(); ++i) {
			if (snapshot.cells[i].passable && !reached[i])
				throw std::runtime_error("Disconnected area on the map");
		}
	}
};
