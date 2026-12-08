#pragma once
#include "Level.h"

class IGame {
public:
	virtual ~IGame() = default;
	virtual ActionResult execute(const Command& command) = 0;
	virtual GameState capture() const = 0;
	virtual void restore(const GameState& state) = 0;
	virtual const Level& world() const = 0;
	virtual const Robot& player() const = 0;
	virtual const Inventory& inventory() const = 0;
	virtual Rules rules() const = 0;
	virtual int levelNumber() const = 0;
	virtual int levelLimit() const = 0;
	virtual int viewMode() const = 0;
	virtual bool won() const = 0;
	virtual bool lost() const = 0;
	virtual std::string mode() const = 0;
};
