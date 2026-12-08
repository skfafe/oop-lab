#pragma once
#include "Palette.h"
#include <vector>
#include <string>
#include "GameField.h"
#include "Robot.h"
#include "Inventory.h"

class IGame;

class ConsoleRenderer {
public:
	void render(const IGame& game, const StandardPalette& palette = StandardPalette{});
	void message(const std::string& text);
	void showMenu();
	void showControls(const std::string& text);
	void promptCommand();
	void promptAbility(bool upgrade);
	void promptTarget();
	void promptItem();
	void showInventory(const Inventory& inventory);
	void showResult(const IGame& game);
	void render(const GameField& field,
					   const Robot& player,
					   const std::vector<Robot*>& enemies,
					   const std::vector<Robot*>& teammates,
					   int mode, const Inventory& inventory,
					   	const StandardPalette& palette = StandardPalette{});
};
