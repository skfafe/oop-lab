#include "RobotAI.h"
#include "Level.h"
#include "MapCheck.h"
#include "Ability.h"
#include "Random.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <unordered_set>

Level::Level(const LevelState& data, Robot& player, Logger* logger) : logger_(logger), player_(player) {
	if (data.width < GameField::MIN_SIZE || data.width > GameField::MAX_SIZE ||
		data.height < GameField::MIN_SIZE || data.height > GameField::MAX_SIZE ||
		data.cells.size() != static_cast<size_t>(data.width * data.height) ||
		data.enemies.size() > 100 || data.teammates.size() > 100 || data.enemies.empty())
		throw std::invalid_argument("Invalid world dimensions or actor count");
	field_ = std::make_unique<GameField>(data.width, data.height, logger);
	for (int y = 0; y < data.height; ++y)
		for (int x = 0; x < data.width; ++x) {
			const auto& cell = data.cells[y * data.width + x];
			if (cell.statuses.size() > 2 || (!cell.passable && !cell.statuses.empty()))
				throw std::invalid_argument("Invalid cell status data");
			if (!cell.passable) field_->setPassable(x, y, false);
			for (int type : cell.statuses) {
				if (type < 1 || type > 5)
					throw std::invalid_argument("Invalid cell status type");
				field_->addCellStatus(x, y, type);
			}
		}
	field_->placeRobot(&player_, data.playerX, data.playerY);
	for (const auto& info : data.enemies) {
		auto robot = Robot::restore(info.robot);
		if (!robot->isEnemy() || !robot->isAlive())
			throw std::invalid_argument("Invalid enemy in level");
		field_->placeRobot(robot.get(), info.x, info.y);
		enemies_.push_back(std::move(robot));
	}
	for (const auto& info : data.teammates) {
		auto robot = Robot::restore(info.robot);
		if (robot->isEnemy() || !robot->isAlive())
			throw std::invalid_argument("Invalid teammate in level");
		field_->placeRobot(robot.get(), info.x, info.y);
		teammates_.push_back(std::move(robot));
	}
	MapCheck{}.validateConnectivity(data);
	moved_ = data.moved;
}

LevelState Level::capture() const {
	LevelState s;
	s.width = field_->getWidth();
	s.height = field_->getHeight();
	s.playerX = field_->getRobotX(&player_);
	s.playerY = field_->getRobotY(&player_);
	s.moved = moved_;
	for (int y = 0; y < s.height; ++y)
		for (int x = 0; x < s.width; ++x) {
			s.cells.push_back({field_->isPassable(x, y), field_->getCellStatuses(x, y)});
		}
	for (const auto& robot : enemies_)
		s.enemies.push_back({robot->capture(), field_->getRobotX(robot.get()),
			field_->getRobotY(robot.get())});
	for (const auto& robot : teammates_)
		s.teammates.push_back({robot->capture(), field_->getRobotX(robot.get()),
			field_->getRobotY(robot.get())});
	return s;
}

ActionResult Level::execute(const Command& command, Inventory& inventory) {
	if (playerDead() || completed()) return {false, false, "Level is already finished."};
	const auto c = command.type;
	if (c == CommandType::EndTurn) {
		endTurn();
		return {true, true, "Turn completed."};
	}
	if (c == CommandType::UseItem) {
		if (!inventory.useItem(command.index - 1, player_))
			return {false, false, "Cannot use this item."};
		return {true, false, "Item used."};
	}
	if (c == CommandType::Up || c == CommandType::Down || c == CommandType::Left || c == CommandType::Right) {
		if (moved_) return {false, false, "Already moved this turn."};
		const int x = field_->getRobotX(&player_), y = field_->getRobotY(&player_);
		const int nx = x + (c == CommandType::Right) - (c == CommandType::Left);
		const int ny = y + (c == CommandType::Down) - (c == CommandType::Up);
		bool interacting = field_->getRobotAt(nx, ny) && field_->getRobotAt(nx, ny) != &player_ &&
						   field_->isPassable(nx, ny) && player_.canMove();
		if (field_->moveRobot(&player_, nx, ny)) {
			moved_ = true;
			return {true, false, "Moved."};
		}
		if (interacting) {
			moved_ = true;
			removeDeadRobots();
			return {true, false, "Interacted with robot."};
		}
		return {false, false, "Move failed: wall, border, occupied cell or slowdown."};
	}
	if (c >= CommandType::Ability1 && c <= CommandType::Ability4) {
		int index = static_cast<int>(c) - static_cast<int>(CommandType::Ability1);
		Ability* a = player_.getAbility(index);
		if (!a) return {false, false, "Ability not learned."};
		bool used = false;
		if (a->getTargetType() == AbilityTarget::Self) used = player_.useAbility(index);
		else if (a->getTargetType() == AbilityTarget::Area)
			used = player_.useAbility(index, *field_);
		else used = player_.useAbility(index, *field_, command.x, command.y);
		if (!used)
			return {false, false, "Ability failed: energy, overload or invalid target."};
		removeDeadRobots();
		return {true, false, std::string("Used ") + a->getName() + "."};
	}
	return {false, false, "Not a game action."};
}

void Level::removeDeadRobots() {
	for (auto it = enemies_.begin(); it != enemies_.end(); ) {
		if (!(*it)->isAlive()) {
			field_->removeRobot(it->get());
			it = enemies_.erase(it);
			player_.gainExperience(20);
		} else ++it;
	}
	for (auto it = teammates_.begin(); it != teammates_.end(); ) {
		if (!(*it)->isAlive()) {
			field_->removeRobot(it->get());
			it = teammates_.erase(it);
		} else ++it;
	}
}

void Level::teammatesTurn() {
	RobotAI ai(*field_, logger_);
	for (const auto& teammate : teammates_) {
		if (!teammate->isAlive()) continue;
		if (logger_) logger_->write(Event::Game, teammate->getName() + " takes turn");
		Robot* target = ai.nearestTarget(*teammate, enemies_);
		if (!target) break;
		ai.moveTowards(*teammate, field_->getRobotX(target), field_->getRobotY(target));
	}
	removeDeadRobots();
}

void Level::enemiesTurn() {
	RobotAI ai(*field_, logger_);
	for (const auto& enemy : enemies_) {
		if (!enemy->isAlive()) continue;
		if (logger_) logger_->write(Event::Game, enemy->getName() + " takes turn");
		Robot* target = ai.nearestTarget(*enemy, teammates_, &player_);
		if (!target) continue;
		ai.useEnemyAbility(*enemy, *target);
		if (target->isAlive())
			ai.moveTowards(*enemy, field_->getRobotX(target), field_->getRobotY(target));
		if (playerDead()) break;
	}
	removeDeadRobots();
}

void Level::endTurn() {
	teammatesTurn();
	if (playerDead() || completed()) {
		moved_ = false;
		return;
	}
	enemiesTurn();
	if (playerDead() || completed()) {
		moved_ = false;
		return;
	}
	player_.processStatuses();
	for (const auto& e : enemies_) e->processStatuses();
	for (const auto& t : teammates_) t->processStatuses();
	removeDeadRobots();
	if (player_.isAlive()) player_.restoreEnergy(5);
	for (const auto& e : enemies_) e->restoreEnergy(5);
	for (const auto& t : teammates_) t->restoreEnergy(5);
	moved_ = false;
}
