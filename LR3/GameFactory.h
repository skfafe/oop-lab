#pragma once
#include "Game.h"
#include <memory>
#include <string>

class GameFactory {
public:
	static std::unique_ptr<IGame> createGame(const std::string& mode, Rules rules = {},
		Logger* logger = nullptr, const GameState* saved = nullptr);
};
