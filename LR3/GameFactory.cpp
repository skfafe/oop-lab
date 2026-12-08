#include "GameFactory.h"
#include "Generators.h"
#include <stdexcept>

std::unique_ptr<IGame> GameFactory::createGame(const std::string& mode, Rules rules,
	Logger* logger, const GameState* saved) {
	if (mode == "fixed")
		return std::make_unique<Game<FixedLevelGenerator, 3>>(FixedLevelGenerator{}, rules, logger, saved);
	if (mode == "random")
		return std::make_unique<Game<RandomLevelGenerator, 3>>(RandomLevelGenerator{}, rules, logger, saved);
	if (mode == "endless")
		return std::make_unique<Game<RandomLevelGenerator, 0>>(RandomLevelGenerator{}, rules, logger, saved);
	throw std::invalid_argument("Unknown campaign mode");
}
