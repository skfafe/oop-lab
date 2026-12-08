#include "SaveSystem.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <utility>

int SaveSystem::checkRange(std::istream& in, int lo, int hi) {
	int value;
	if (!(in >> value)) throw std::runtime_error("Truncated or invalid save data");
	if (value < lo || value > hi)
		throw std::runtime_error("Save contains a value outside its valid range");
	return value;
}

void SaveSystem::writeRobot(std::ostream& out, const RobotState& robot) {
	out << std::quoted(robot.name) << ' ' << robot.health << ' ' << robot.maxHealth << ' '
		<< robot.attack << ' ' << robot.energy << ' ' << robot.maxEnergy << ' '
		<< robot.experience << ' ' << robot.experienceToRank << ' ' << robot.rank << ' '
		<< robot.upgradePoints << ' ' << robot.attackBonus << ' ' << robot.boostTurns << ' '
		<< int(robot.enemy) << ' ' << robot.abilities.size() << ' ' << robot.statuses.size() << '\n';
	for (const auto& a : robot.abilities) out << a.type << ' ' << a.level << '\n';
	for (const auto& snapshot : robot.statuses)
		out << snapshot.type << ' ' << snapshot.value << ' ' << int(snapshot.fresh) << '\n';
}

RobotState SaveSystem::readRobot(std::istream& in) {
	RobotState robot;
	if (!(in >> std::quoted(robot.name))) throw std::runtime_error("Missing robot name");
	if (robot.name.empty() || robot.name.size() > 64)
		throw std::runtime_error("Bad robot name");
	robot.health = checkRange(in, 0, 100000);
	robot.maxHealth = checkRange(in, 1, 100000);
	robot.attack = checkRange(in, 1, 2000000);
	robot.energy = checkRange(in, 0, 100000);
	robot.maxEnergy = checkRange(in, 1, 100000);
	robot.experience = checkRange(in, 0, 1000000);
	robot.experienceToRank = checkRange(in, 1, 1000000);
	robot.rank = checkRange(in, 1, 1000);
	robot.upgradePoints = checkRange(in, 0, 1000);
	robot.attackBonus = checkRange(in, 0, 100000);
	robot.boostTurns = checkRange(in, 0, 1000);
	robot.enemy = checkRange(in, 0, 1) == 1;
	const int abilityCount = checkRange(in, 0, 4), statusCount = checkRange(in, 0, 4);
	for (int i = 0; i < abilityCount; ++i)
		robot.abilities.push_back({checkRange(in, 1, 4), checkRange(in, 1, 1000)});
	for (int i = 0; i < statusCount; ++i) {
		StatusState snapshot;
		snapshot.type = checkRange(in, 1, 4);
		snapshot.value = checkRange(in, 1, 100000);
		snapshot.fresh = checkRange(in, 0, 1) == 1;
		robot.statuses.push_back(snapshot);
	}
	return robot;
}

void SaveSystem::writeUnit(std::ostream& out, const UnitState& unit) {
	out << unit.x << ' ' << unit.y << '\n';
	writeRobot(out, unit.robot);
}

UnitState SaveSystem::readUnit(std::istream& in) {
	UnitState unit;
	unit.x = checkRange(in, 0, 29);
	unit.y = checkRange(in, 0, 29);
	unit.robot = readRobot(in);
	return unit;
}

void SaveSystem::writeState(std::ostream& out, const GameState& snapshot) {
	out << "ROBOTGAME_LAB3 2\n" << std::quoted(snapshot.mode) << ' ' << snapshot.level << ' '
		<< snapshot.limit << ' ' << snapshot.viewMode << '\n';
	out << snapshot.rules.difficulty << ' ' << snapshot.rules.modifiers << ' '
		<< int(snapshot.abilityUsed) << '\n';
	writeRobot(out, snapshot.player);
	out << snapshot.inventory.size() << '\n';
	for (int t : snapshot.inventory) out << t << ' ';
	out << '\n';
	const auto& w = snapshot.world;
	out << w.width << ' ' << w.height << ' ' << w.playerX << ' ' << w.playerY
		<< ' ' << int(w.moved) << '\n';
	for (const auto& cell : w.cells) {
		out << int(cell.passable) << ' ' << cell.statuses.size();
		for (int status : cell.statuses) out << ' ' << status;
		out << '\n';
	}
	out << w.enemies.size() << ' ' << w.teammates.size() << '\n';
	for (const auto& e : w.enemies) writeUnit(out, e);
	for (const auto& t : w.teammates) writeUnit(out, t);
	out << "END_SAVE\n";
}

GameState SaveSystem::readState(std::istream& in) {
	std::string magic;
	if (!(in >> magic) || magic != "ROBOTGAME_LAB3")
		throw std::runtime_error("Unsupported or invalid save header");
	int version = checkRange(in, 1, 2);
	GameState snapshot;
	if (!(in >> std::quoted(snapshot.mode))) throw std::runtime_error("Missing game mode");
	if (snapshot.mode != "fixed" && snapshot.mode != "random" && snapshot.mode != "endless")
		throw std::runtime_error("Invalid saved game mode");
	snapshot.level = checkRange(in, 1, 1000000);
	snapshot.limit = checkRange(in, 0, 3);
	snapshot.viewMode = checkRange(in, 0, 3);
	if (version == 2) {
		snapshot.rules.difficulty = checkRange(in, 1, 3);
		snapshot.rules.modifiers = checkRange(in, 0, 15);
		snapshot.rules.validate();
		snapshot.abilityUsed = checkRange(in, 0, 1);
	}
	snapshot.player = readRobot(in);
	int items = checkRange(in, 0, 1000);
	for (int i = 0; i < items; ++i) snapshot.inventory.push_back(checkRange(in, 1, 3));
	auto& w = snapshot.world;
	w.width = checkRange(in, 5, 30);
	w.height = checkRange(in, 5, 30);
	w.playerX = checkRange(in, 0, w.width - 1);
	w.playerY = checkRange(in, 0, w.height - 1);
	w.moved = checkRange(in, 0, 1) == 1;
	for (int i = 0; i < w.width * w.height; ++i) {
		CellState cell;
		cell.passable = checkRange(in, 0, 1) == 1;
		int count = checkRange(in, 0, 2);
		for (int j = 0; j < count; ++j) cell.statuses.push_back(checkRange(in, 1, 5));
		w.cells.push_back(std::move(cell));
	}
	int enemyCount = checkRange(in, 1, 100), allyCount = checkRange(in, 0, 100);
	for (int i = 0; i < enemyCount; ++i) w.enemies.push_back(readUnit(in));
	for (int i = 0; i < allyCount; ++i) w.teammates.push_back(readUnit(in));
	std::string end;
	if (!(in >> end) || end != "END_SAVE") throw std::runtime_error("Missing save end marker");
	if (in >> end) throw std::runtime_error("Unexpected trailing save data");
	return snapshot;
}

void SaveSystem::save(const GameState& state, const std::string& filename) {

	if (std::filesystem::exists(filename) && !std::filesystem::is_regular_file(filename))
		throw std::runtime_error("Save destination is not a regular file");
	const std::string temp = filename + ".tmp";
	{
		std::ofstream out(temp, std::ios::trunc | std::ios::binary);
		if (!out) throw std::runtime_error("Cannot create save file");
		writeState(out, state);
		out.close();
		if (!out) throw std::runtime_error("Cannot write save file");
	}
	std::error_code ec;
	std::filesystem::rename(temp, filename, ec);
	if (ec) {
		const auto backup = filename + ".bak";
		if (std::filesystem::exists(backup)) throw std::runtime_error("Backup already exists");
		ec.clear();
		std::filesystem::rename(filename, backup, ec);
		if (ec && std::filesystem::exists(filename))
			throw std::runtime_error("Cannot replace save");
		ec.clear();
		std::filesystem::rename(temp, filename, ec);
		if (ec) {
			std::error_code recover;
			std::filesystem::rename(backup, filename, recover);
			throw std::runtime_error("Cannot replace save");
		}
		std::filesystem::remove(backup, ec);
	}
}

GameState SaveSystem::load(const std::string& filename) {
	std::error_code ec;
	auto size = std::filesystem::file_size(filename, ec);
	if (ec) throw std::runtime_error("Cannot access save: " + ec.message());
	if (size > 500000) throw std::runtime_error("Save file too large");
	std::ifstream in(filename, std::ios::binary);
	if (!in) throw std::runtime_error("Cannot open save");
	return readState(in);
}
