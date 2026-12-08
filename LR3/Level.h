#pragma once
#include "ActionResult.h"
#include "GameState.h"
#include "Logger.h"
#include "Command.h"
#include "GameField.h"
#include "Robot.h"
#include "Inventory.h"
#include <memory>
#include <vector>

class Level {
public:
	Level(const LevelState& data, Robot& player, Logger* logger = nullptr);
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	ActionResult execute(const Command& command, Inventory& inventory);
	LevelState capture() const;
	const GameField& field() const { return *field_; }
	const std::vector<std::unique_ptr<Robot>>& enemies() const { return enemies_; }
	const std::vector<std::unique_ptr<Robot>>& teammates() const { return teammates_; }
	bool completed() const { return enemies_.empty(); }
	bool playerDead() const { return !player_.isAlive(); }
	bool moved() const { return moved_; }
private:
	void removeDeadRobots();
	void teammatesTurn();
	void enemiesTurn();
	void endTurn();

	Logger* logger_;
	Robot& player_;
	std::unique_ptr<GameField> field_;
	std::vector<std::unique_ptr<Robot>> enemies_, teammates_;
	bool moved_ = false;
};
