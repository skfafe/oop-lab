#include "FileLogger.h"
#include "SingleLogFile.h"
#include "SeparateLogFiles.h"
#include "FilePalette.h"
#include "Application.h"
#include "GameFactory.h"
#include "SaveSystem.h"
#include "ConsoleRenderer.h"
#include "Ability.h"
#include <exception>
#include <utility>

Application::Application(std::istream& input) : input_(input) {
	selectPalette<StandardPalette>();
	std::string warning;
	input_.readControls("controls.txt", warning);
	renderer_.message(warning);
}

void Application::log(Event event, const std::string& message) {
	if (logger_) logger_->write(event, message);
}

void Application::settings() {
	renderer_.message("Display: 1 standard, 2 palette.txt");
	int display = input_.readInteger();
	if (display == 1) selectPalette<StandardPalette>();
	else if (display == 2) selectPalette<FilePalette>();
	else throw std::invalid_argument("Invalid display choice");
	renderer_.message("Logging: add 1 program, 2 game, 4 program errors, 8 game errors (0 off, 15 all)");
	int mask = input_.readInteger();
	if (mask < 0 || mask > 15) throw std::invalid_argument("Invalid logging mask");
	if (!mask) {
		logger_.reset();
		return;
	}
	renderer_.message("Log files: 1 combined, 2 separate information and errors");
	int layout = input_.readInteger();
	if (layout == 1) logger_ = std::make_unique<FileLogger<SingleLogFile>>(mask);
	else if (layout == 2) logger_ = std::make_unique<FileLogger<SeparateLogFiles>>(mask);
	else throw std::invalid_argument("Invalid log layout");
	log(Event::Program, "Logging configured");
}

bool Application::loadGame() {
	log(Event::Program, "Loading " + savePath_);
	try {
		GameState state = saves_.load(savePath_);
		auto candidate = GameFactory::createGame(state.mode, state.rules, logger_.get(), &state);
		game_ = std::move(candidate);
		log(Event::Program, "Game loaded");
		renderer_.message("Game loaded successfully.");
		return true;
	} catch (const std::exception& ex) {
		log(Event::ProgramError, ex.what());
		renderer_.message(std::string("Load rejected; current game is unchanged: ") + ex.what());
		return false;
	}
}

void Application::play() {
	renderer_.showControls(input_.bindings());
	while (game_ && !game_->won() && !game_->lost()) {
		renderer_.render(*game_, *palette_);

		bool skillChoice = (game_->player().getAbilityCount() == 0 || game_->player().getUpgradePoints() > 0);
		if (skillChoice) renderer_.promptAbility(game_->player().getAbilityCount() > 0);
		else renderer_.promptCommand();
		Command action = input_.readCommand();
		if (skillChoice && action.type >= CommandType::Ability1 && action.type <= CommandType::Ability4) {
			int abilityType = static_cast<int>(action.type) - static_cast<int>(CommandType::Ability1) + 1;
			action.type = CommandType::ChooseAbility;
			action.index = abilityType;
		}
		if (skillChoice && action.type != CommandType::ChooseAbility &&
			action.type != CommandType::Save && action.type != CommandType::Load &&
			action.type != CommandType::Menu) {
			renderer_.message("Select an ability, or save/load/return to menu.");
			continue;
		}
		if (action.type == CommandType::Menu) {
			log(Event::Program, "Returning to main menu");
			renderer_.message("Returning to main menu.");
			game_.reset();
			return;
		}
		if (action.type == CommandType::Save) {
			try {
				log(Event::Program, "Saving " + savePath_);
				saves_.save(game_->capture(), savePath_);
				renderer_.message("Game saved to savegame.txt.");
			} catch (const std::exception& ex) {
				log(Event::ProgramError, ex.what());
				renderer_.message(std::string("Save failed: ") + ex.what());
			}
			continue;
		}
		if (action.type == CommandType::Load) {
			loadGame();
			continue;
		}
		if (action.type == CommandType::Inventory) {
			renderer_.showInventory(game_->inventory());
			continue;
		}
		if (action.type == CommandType::UseItem) {
			renderer_.showInventory(game_->inventory());
			if (game_->inventory().getCount() == 0) continue;
			renderer_.promptItem();
			action.index = input_.readInteger();
		}
		if (action.type >= CommandType::Ability1 && action.type <= CommandType::Ability4) {
			int index = static_cast<int>(action.type) - static_cast<int>(CommandType::Ability1);
			Ability* a = game_->player().getAbility(index);
			if (a && a->getTargetType() == AbilityTarget::Position) {
				renderer_.promptTarget();
				if (!input_.readCoordinates(action.x, action.y)) {
					log(Event::GameError, "Invalid target coordinates");
					renderer_.message("Invalid coordinates.");
					continue;
				}
			}
		}
		try {
			auto result = game_->execute(action);
			std::string detail = "Player: " + result.message;
			if (action.type >= CommandType::Ability1 && action.type <= CommandType::Ability4) {
				int slot = static_cast<int>(action.type) - static_cast<int>(CommandType::Ability1);
				auto* ability = game_->player().getAbility(slot);
				if (ability && ability->getTargetType() == AbilityTarget::Position)
					detail += " target (" + std::to_string(action.x) + "," + std::to_string(action.y) + ")";
			}
			if (action.type == CommandType::ChooseAbility)
				detail += " skill " + std::to_string(action.index);
			log(result.succeeded ? Event::Game : Event::GameError, detail);
			renderer_.message(result.message);
		} catch (const std::exception& ex) {
			log(Event::ProgramError, ex.what());
			renderer_.message(std::string("Action failed: ") + ex.what());
		}
	}
	if (game_) {
		renderer_.render(*game_, *palette_);
		renderer_.showResult(*game_);
	}
	game_.reset();
}

void Application::run() {
	while (true) {
		renderer_.showMenu();
		int choice = input_.readInteger();
		if (choice == 5 || choice == -1) {
			log(Event::Program, "Exit");
			return;
		}
		if (choice == 6) {
			try {
				settings();
			} catch (const std::exception& ex) {
				log(Event::ProgramError, ex.what());
				renderer_.message(ex.what());
			}
			continue;
		}
		if (choice == 4) {
			if (loadGame()) play();
			continue;
		}
		if (choice < 1 || choice > 3) {
			renderer_.message("Invalid menu option.");
			continue;
		}
		try {
			renderer_.message("Difficulty: 1 easy, 2 normal, 3 hard");
			Rules rules = Rules::roll(input_.readInteger());
			game_ = GameFactory::createGame(choice == 1 ? "fixed" : choice == 2 ? "random" : "endless", rules, logger_.get());
			log(Event::Program, "New " + game_->mode() + " game, difficulty " + std::to_string(rules.difficulty));
			renderer_.message("New game started.");
			play();
		} catch (const std::exception& ex) {
			log(Event::ProgramError, ex.what());
			renderer_.message(std::string("Game setup failed: ") + ex.what());
			game_.reset();
		}
	}
}
