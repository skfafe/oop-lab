#include "MapCheck.h"
#include "Generators.h"
#include "Random.h"
#include <algorithm>
#include <fstream>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class LevelBuilder {
public:
	RobotState basicEnemy(int i, int rank) {
		RobotState data;
		data.name = "Enemy" + std::to_string(i);
		data.rank = rank;
		data.health = data.maxHealth = 40 + (rank - 1) * 10;
		data.attack = 8 + (rank - 1) * 2;
		data.energy = data.maxEnergy = 30 + (rank - 1) * 5;
		data.experienceToRank = 25;
		data.enemy = true;
		data.abilities.push_back({Random::intInRange(3, 4), 1});
		return data;
	}
	RobotState basicTeammate(int i) {
		RobotState data;
		data.name = "Teammate" + std::to_string(i);
		data.health = data.maxHealth = 60;
		data.attack = 10;
		data.energy = data.maxEnergy = 30;
		data.experienceToRank = 25;
		return data;
	}

};

FixedLevelGenerator::FixedLevelGenerator(std::string file) : file_(std::move(file)) {}
LevelState FixedLevelGenerator::generate(int number) const {
	LevelBuilder builder;
	MapCheck map;
	std::ifstream in(file_);
	if (!in) throw std::runtime_error("Cannot open fixed level file: " + file_);
	std::string header;
	int w = 0, h = 0;
	for (int n = 1; in >> header >> w >> h; ++n) {
		if (header != "LEVEL" || w < 5 || w > 30 || h < 5 || h > 30)
			throw std::runtime_error("Invalid level file header");
		LevelState data;
		data.width = w;
		data.height = h;
		int players = 0;
		for (int y = 0; y < h; ++y) {
			std::string row;
			if (!(in >> row) || static_cast<int>(row.size()) != w)
				throw std::runtime_error("Invalid fixed level row");
			for (int x = 0; x < w; ++x) {
				char c = row[x];
				CellState cell;
				if (c == '#') cell.passable = false;
				else if (c == 'P') {
					++players;
					data.playerX = x;
					data.playerY = y;
				} else if (c == 'E')
					data.enemies.push_back({builder.basicEnemy(static_cast<int>(data.enemies.size()) + 1, n), x, y});
				else if (c == 'T')
					data.teammates.push_back({builder.basicTeammate(static_cast<int>(data.teammates.size()) + 1), x, y});
				else if (c >= '1' && c <= '5') cell.statuses.push_back(c - '0');
				else if (c != '.') throw std::runtime_error("Unknown symbol in level");
				data.cells.push_back(std::move(cell));
			}
		}
		if (!(in >> header) || header != "END")
			throw std::runtime_error("Missing END in fixed level file");
		if (players != 1 || data.enemies.empty() || data.enemies.size() > 100 || data.teammates.size() > 100)
			throw std::runtime_error("Invalid fixed level units");
		map.validateConnectivity(data);
		if (n == number) return data;
	}
	throw std::runtime_error("Fixed level number is missing: " + std::to_string(number));
}

LevelState RandomLevelGenerator::generate(int number) const {
	LevelBuilder builder;
	MapCheck map;
	if (number < 1 || number > 1000000) throw std::invalid_argument("Bad level number");
	LevelState data;
	data.width = 12;
	data.height = 10;
	int enemyCount = 3 + std::min(number - 1, 10);

	for (int attempt = 0; attempt < 1000; ++attempt) {
		data.cells.assign(data.width * data.height, CellState{});
		data.enemies.clear();
		data.teammates.clear();
		data.moved = false;
		for (int y = 0; y < data.height; ++y)
			for (int x = 0; x < data.width; ++x) {
				if (Random::intInRange(1, 100) <= 12)
					data.cells[map.cellIndex(data, x, y)].passable = false;
			}
		std::vector<std::pair<int, int>> free;
		for (int y = 0; y < data.height; ++y)
			for (int x = 0; x < data.width; ++x)
				if (data.cells[map.cellIndex(data, x, y)].passable) free.push_back({x, y});

		if (static_cast<int>(free.size()) < enemyCount + 3 + 70) continue;
		for (int i = static_cast<int>(free.size()) - 1; i > 0; --i)
			std::swap(free[i], free[Random::intInRange(0, i)]);
		data.playerX = free[0].first;
		data.playerY = free[0].second;
		for (int i = 0; i < enemyCount; ++i) {
			auto [x, y] = free[i + 1];
			auto enemy = builder.basicEnemy(i + 1, std::min(50, number));
			enemy.attack += std::max(0, number - 50);
			data.enemies.push_back({enemy, x, y});
		}
		for (int i = 0; i < 2; ++i) {
			auto [x, y] = free[enemyCount + i + 1];
			data.teammates.push_back({builder.basicTeammate(i + 1), x, y});
		}
		try {
			map.validateConnectivity(data);
		} catch (const std::runtime_error&) { continue; }

		const int statusCells = std::min(70, 12 + 3 * (number - 1));
		const int doubleCells = std::min(statusCells, 2 + (number - 1));
		for (int i = 0; i < statusCells; ++i) {
			auto [x, y] = free[enemyCount + 3 + i];
			auto& effects = data.cells[map.cellIndex(data, x, y)].statuses;
			effects.push_back(Random::intInRange(1, 5));
			if (i < doubleCells) effects.push_back(Random::intInRange(1, 5));
		}
		return data;
	}
	throw std::runtime_error("Could not generate a connected level");
}
