#include "GameField.h"
#include "Robot.h"
#include "Slowdown.h"
#include "Overload.h"
#include "Burning.h"
#include "Shield.h"
#include "ItemPickup.h"
#include "Random.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <memory>

GameField::GameField(int width, int height, Logger* logger) : logger_(logger), width_(width),
	height_(height) {
	if (width < MIN_SIZE || width > MAX_SIZE ||
		height < MIN_SIZE || height > MAX_SIZE) {
		throw std::invalid_argument("Invalid field size");
	}
	cells_.resize(height_);
	for (auto& row : cells_) row.resize(width_);
}

GameField::~GameField() = default;
int GameField::getWidth() const { return width_; }
int GameField::getHeight() const { return height_; }

bool GameField::isValidPosition(int x, int y) const {
	return x >= 0 && x < width_ && y >= 0 && y < height_;
}

bool GameField::isPassable(int x, int y) const {
	return isValidPosition(x, y) && cells_[y][x].isPassable();
}

void GameField::setPassable(int x, int y, bool value) {
	if (!isValidPosition(x, y)) throw std::out_of_range("Coordinates out of field");
	if (!value && isCellOccupied(x, y))
		throw std::invalid_argument("Cannot put a wall under a robot");
	cells_[y][x].setPassable(value);
}

void GameField::addCellStatus(int x, int y, int type) {
	if (!isValidPosition(x, y)) throw std::out_of_range("Coordinates out of field");
	cells_[y][x].addStatus(type);
}

int GameField::getCellStatusCount(int x, int y) const {
	if (!isValidPosition(x, y)) return 0;
	return cells_[y][x].getStatusCount();
}

const std::vector<int>& GameField::getCellStatuses(int x, int y) const {
	if (!isValidPosition(x, y)) throw std::out_of_range("Cell coordinate out of range");
	return cells_[y][x].getStatuses();
}

void GameField::placeRobot(Robot* robot, int x, int y) {
	if (robot == nullptr || !isPassable(x, y) || isCellOccupied(x, y)) {
		throw std::invalid_argument("Cannot place robot on this cell");
	}
	for (auto& position : robots_) {
		if (position.robot == robot) {
			position.x = x;
			position.y = y;
			return;
		}
	}
	robots_.push_back({robot, x, y});
}

void GameField::removeRobot(Robot* robot) {
	robots_.erase(std::remove_if(robots_.begin(), robots_.end(),
		[robot](const RobotPosition& position) { return position.robot == robot; }),
		robots_.end());
}

Robot* GameField::getRobotAt(int x, int y) const {
	for (const auto& position : robots_) {
		if (position.x == x && position.y == y) return position.robot;
	}
	return nullptr;
}

bool GameField::isCellOccupied(int x, int y) const {
	return getRobotAt(x, y) != nullptr;
}

int GameField::getRobotX(Robot* robot) const {
	for (const auto& position : robots_) {
		if (position.robot == robot) return position.x;
	}
	throw std::runtime_error("Robot not found on field");
}

int GameField::getRobotY(Robot* robot) const {
	for (const auto& position : robots_) {
		if (position.robot == robot) return position.y;
	}
	throw std::runtime_error("Robot not found on field");
}

std::vector<Robot*> GameField::getRobotsInRange(int x, int y, int radius) const {
	std::vector<Robot*> result;
	for (const auto& position : robots_) {
		if (std::max(std::abs(position.x - x), std::abs(position.y - y)) <= radius) {
			result.push_back(position.robot);
		}
	}
	return result;
}

void GameField::applyCellStatus(Robot* robot, int x, int y) {
	int type = cells_[y][x].takeRandomStatus();
	if (type == 1) robot->addStatus(std::make_unique<Slowdown>());
	if (type == 2) robot->addStatus(std::make_unique<Overload>());
	if (type == 3) robot->addStatus(std::make_unique<Burning>(3));
	if (type == 4) robot->addStatus(std::make_unique<Shield>(15));
	if (type == 5) robot->addStatus(std::make_unique<ItemPickup>(Random::intInRange(1, 3)));
}

bool GameField::moveRobot(Robot* robot, int newX, int newY) {
	if (!robot->isAlive() || !robot->canMove() || !isPassable(newX, newY)) return false;
	int x = getRobotX(robot);
	int y = getRobotY(robot);
	if (std::abs(newX - x) + std::abs(newY - y) != 1) return false;
	Robot* other = getRobotAt(newX, newY);
	if (other != nullptr) {
		if (logger_)
			logger_->write(Event::Game, robot->getName() + " interacts with " + other->getName());
		robot->interact(*other);
		return false;
	}
	for (auto& position : robots_) {
		if (position.robot == robot) {
			if (logger_) logger_->write(Event::Game, robot->getName() + " moved from (" +
				std::to_string(position.x) + "," + std::to_string(position.y) + ") to (" +
				std::to_string(newX) + "," + std::to_string(newY) + ")");
			position.x = newX;
			position.y = newY;
			applyCellStatus(robot, newX, newY);
			return true;
		}
	}
	return false;
}

bool GameField::teleportRobot(Robot* robot, int newX, int newY) {
	if (!robot->isAlive() || !robot->canMove() ||
		!isPassable(newX, newY) || isCellOccupied(newX, newY)) return false;
	for (auto& position : robots_) {
		if (position.robot == robot) {
			if (logger_) logger_->write(Event::Game, robot->getName() + " moved from (" +
				std::to_string(position.x) + "," + std::to_string(position.y) + ") to (" +
				std::to_string(newX) + "," + std::to_string(newY) + ")");
			position.x = newX;
			position.y = newY;
			applyCellStatus(robot, newX, newY);
			return true;
		}
	}
	return false;
}
