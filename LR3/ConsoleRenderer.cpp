#include "ConsoleRenderer.h"
#include "Ability.h"
#include "Game.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

void ConsoleRenderer::render(const GameField& field,
							 const Robot& player,
							 const std::vector<Robot*>& enemies,
							 const std::vector<Robot*>& teammates,
							 int mode, const Inventory& inventory, const StandardPalette& palette) {
#ifdef _WIN32
	HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD settings = 0;
	if (console != INVALID_HANDLE_VALUE && GetConsoleMode(console, &settings)) {
		SetConsoleMode(console, settings | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	}
#endif
	const char* modes[] = {"Standard", "Enemies", "Walls", "Status cells"};
	int w = field.getWidth();
	int h = field.getHeight();
	std::cout << "\nView mode: " << modes[mode] << "\n   ";
	for (int x = 0; x < w; ++x) std::cout << x % 10 << ' ';
	std::cout << '\n';

	for (int y = 0; y < h; ++y) {
		std::cout << y % 10 << "  ";
		for (int x = 0; x < w; ++x) {
			int statuses = field.getCellStatusCount(x, y);
			int entity = statuses ? statuses + 1 : 0;
			if (!field.isPassable(x, y)) entity = 1;
			Robot* robot = field.getRobotAt(x, y);
			if (robot) entity = robot == &player ? 4 : robot->isEnemy() ? 5 : 6;
			auto tile = palette.style(mode, entity, statuses > 0);
			if (tile.color) std::cout << "\033[" << tile.color << 'm';
			std::cout << tile.symbol;
			if (tile.color) std::cout << "\033[0m";
			std::cout << ' ';
		}
		std::cout << '\n';
	}

	std::cout << "\nPlayer: HP " << player.getHealth() << "/" << player.getMaxHealth()
			  << ", ATK " << player.getAttack()
			  << ", EN " << player.getEnergy() << "/" << player.getMaxEnergy()
			  << ", EXP " << player.getExperience() << "/" << player.getExperienceToRankUp()
			  << ", RANK " << player.getRank() << '\n';
	if (player.getAttackBoostTurns() > 0) {
		std::cout << "Attack boost turns: " << player.getAttackBoostTurns() << '\n';
	}
	std::cout << "Enemies: " << enemies.size()
			  << ", Teammates: " << teammates.size() << '\n';
	std::cout << "Statuses: " << player.getStatusText() << '\n';
	std::cout << "Abilities: ";
	for (int i = 0; i < player.getAbilityCount(); ++i) {
		Ability* ability = player.getAbility(i);
		std::cout << '[' << i + 1 << "] " << ability->getName()
				  << " (level " << ability->getLevel()
				  << ", energy " << ability->getCost() << ")  ";
	}
	std::cout << "\nInventory: " << inventory.getCount() << " items (press i to show)\n";
	std::cout << "Legend: " << palette.style(mode, 1, false).symbol << " wall, "
			  << palette.style(mode, 2, true).symbol << " one status, "
			  << palette.style(mode, 3, true).symbol << " two statuses\n";
}

void ConsoleRenderer::render(const IGame& game, const StandardPalette& palette) {
	std::vector<Robot*> enemies, teammates;
	for (const auto& e : game.world().enemies()) enemies.push_back(e.get());
	for (const auto& t : game.world().teammates()) teammates.push_back(t.get());
	std::cout << "\n=== " << game.mode() << " | Level " << game.levelNumber();
	if (game.levelLimit()) std::cout << "/" << game.levelLimit();
	auto rules = game.rules();
	std::cout << " | Difficulty " << rules.difficulty;
	if (rules.has(SingleAbility)) std::cout << " | One ability per turn";
	if (rules.has(RandomStatus)) std::cout << " | Random status each turn";
	if (rules.has(KeepStatuses)) std::cout << " | Keep statuses between levels";
	if (rules.has(BlockUpgrades)) std::cout << " | Learn new skills only";
	std::cout << " ===\n";
	render(game.world().field(), game.player(), enemies, teammates, game.viewMode(),
		game.inventory(), palette);
}

void ConsoleRenderer::message(const std::string& text) {
	if (!text.empty()) std::cout << text << '\n';
}

void ConsoleRenderer::showMenu() {
	std::cout << "\n=== ROBOT GAME: LAB 3 ===\n"
		<< "1 - New fixed campaign (3 levels, loaded from file)\n"
		<< "2 - New random campaign (3 increasingly hard levels)\n"
		<< "3 - New endless campaign\n"
		<< "4 - Load savegame\n"
		<< "5 - Exit\n6 - Display and logging settings\nChoice: ";
}

void ConsoleRenderer::showControls(const std::string& text) {
	std::cout << "Controls: " << text << "\n";
}

void ConsoleRenderer::promptCommand() { std::cout << "\nCommand: "; }
void ConsoleRenderer::promptAbility(bool upgrade) {
	std::cout << (upgrade ? "Rank up! Choose or improve a skill:\n" : "Choose your first skill:\n")
		<< "Use your configured Ability1..4 keys. Save/Load/Menu are also available.\nChoice: ";
}

void ConsoleRenderer::promptTarget() { std::cout << "Target x y: "; }
void ConsoleRenderer::promptItem() { std::cout << "Item number: "; }
void ConsoleRenderer::showInventory(const Inventory& inventory) {
	std::cout << "Inventory (" << inventory.getCount() << "):\n";
	if (inventory.getCount() == 0) std::cout << "  Empty\n";
	for (int i = 0; i < inventory.getCount(); ++i)
		std::cout << i + 1 << " - " << inventory.getItemName(inventory.getItem(i)) << '\n';
}

void ConsoleRenderer::showResult(const IGame& game) {
	if (game.won()) std::cout << "All " << game.levelLimit() << " levels complete! Victory!\n";
	else if (game.lost()) std::cout << "Player died. Game over!\n";
}
