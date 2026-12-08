#pragma once
#include "RobotPosition.h"
#include <vector>
#include "Cell.h"
#include "Logger.h"

class Robot;

class GameField {
public:
	static const int MIN_SIZE = 5;
	static const int MAX_SIZE = 30;

	GameField(int width, int height, Logger* logger = nullptr);
	~GameField();
	GameField(const GameField&) = delete;
	GameField& operator=(const GameField&) = delete;

	int getWidth() const;
	int getHeight() const;
	bool isValidPosition(int x, int y) const;
	bool isPassable(int x, int y) const;
	void setPassable(int x, int y, bool value);
	void addCellStatus(int x, int y, int type);
	int getCellStatusCount(int x, int y) const;
	const std::vector<int>& getCellStatuses(int x, int y) const;

	void placeRobot(Robot* robot, int x, int y);
	void removeRobot(Robot* robot);
	Robot* getRobotAt(int x, int y) const;
	bool isCellOccupied(int x, int y) const;
	int getRobotX(Robot* robot) const;
	int getRobotY(Robot* robot) const;
	std::vector<Robot*> getRobotsInRange(int x, int y, int radius) const;

	bool moveRobot(Robot* robot, int newX, int newY);
	bool teleportRobot(Robot* robot, int newX, int newY);

private:
	void applyCellStatus(Robot* robot, int x, int y);
	Logger* logger_;
	int width_;
	int height_;
	std::vector<std::vector<Cell>> cells_;

	std::vector<RobotPosition> robots_;
};
