#pragma once
#include "Level.h"
#include "Factory.h"
#include "Generators.h"
#include "Ability.h"
#include "Status.h"
#include "Logger.h"
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "IGame.h"

template<class Generator, int LevelCount>
class Game final : public IGame {
	static_assert(LevelCount >= 0, "Level count cannot be negative");
public:
	explicit Game(Generator generator = Generator{}, Rules rules = {}, Logger* logger = nullptr,
		const GameState* saved = nullptr)
		: generator_(std::move(generator)), rules_(rules), logger_(logger) {
		if (saved) {
			restore(*saved);
			return;
		}
		rules_.validate();
		player_ = std::make_unique<Robot>("Player", 100, 15, 50, 30);
		player_->setInventory(&inventory_);
		level_ = buildLevel(1);
	}
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	ActionResult execute(const Command& command) override {
		if (won_ || lost()) return {false, false, "Game finished. Return to menu."};
		if (command.type == CommandType::View) {
			viewMode_ = (viewMode_ + 1) % 4;
			return {true, false, "View changed."};
		}
		if (command.type == CommandType::Inventory)
			return {true, false, "Inventory shown."};
		if (command.type == CommandType::ChooseAbility) {
			int type = command.index;
			if (type < 1 || type > 4) return {false, false, "Ability type must be 1..4."};
			if (player_->getAbilityCount() != 0 && player_->getUpgradePoints() == 0)
				return {false, false, "No upgrade points."};
			if (player_->hasAbility(type)) {
				if (rules_.has(BlockUpgrades))
					return {false, false, "Only new abilities may be learned."};
				for (int i = 0; i < player_->getAbilityCount(); ++i) {
					Ability* a = player_->getAbility(i);
					if (a->getType() == type) {
						a->upgrade();
						break;
					}
				}
			} else player_->addAbility(Factory::makeAbility(type));
			if (player_->getUpgradePoints() > 0) player_->spendUpgradePoint();
			return {true, false, "Ability selected or improved."};
		}
		if (player_->getAbilityCount() == 0)
			return {false, false, "Choose your first ability before playing."};
		if (command.type == CommandType::Save || command.type == CommandType::Load ||
			command.type == CommandType::Menu)
			return {false, false, "Save, load and menu are handled by the application."};
		const bool isAbility = command.type >= CommandType::Ability1 && command.type <= CommandType::Ability4;
		if (isAbility && rules_.has(SingleAbility) && abilityUsed_)
			return {false, false, "Ability already used this turn."};
		const int oldRank = player_->getRank();
		ActionResult result = level_->execute(command, inventory_);
		if (isAbility && result.succeeded) abilityUsed_ = true;
		if (result.endedTurn) abilityUsed_ = false;
		if (player_->getRank() > oldRank && logger_)
			logger_->write(Event::Game, "Player rank " + std::to_string(player_->getRank()));
		if (rules_.has(BlockUpgrades) && player_->getAbilityCount() == 4)
			while (player_->getUpgradePoints() > 0) player_->spendUpgradePoint();
		if (!level_->playerDead() && level_->completed()) {
			if constexpr (LevelCount != 0) {
				if (levelNumber_ >= LevelCount) {
					won_ = true;
					result.message += " Campaign won!";
					return result;
				}
			}

			auto next = buildLevel(levelNumber_ + 1);

			player_->prepareForNextLevel(rules_.has(KeepStatuses));
			abilityUsed_ = false;
			level_ = std::move(next);
			++levelNumber_;
			result.message += " Next level started!";
		}
		if (result.endedTurn && rules_.has(RandomStatus) && !level_->playerDead() && !won_) {
			int type = Random::intInRange(1, 4);
			player_->addStatus(Factory::makeStatus(type, type == 4 ? 10 : type == 3 ? 3 : 1));
		}
		if (level_->playerDead()) result.message += " Player defeated.";
		return result;
	}

	GameState capture() const override {
		if (won_ || lost()) throw std::runtime_error("Only active games can be saved");
		GameState snapshot;
		snapshot.rules = rules_;
		snapshot.abilityUsed = abilityUsed_;
		snapshot.mode = mode();
		snapshot.level = levelNumber_;
		snapshot.limit = LevelCount;
		snapshot.viewMode = viewMode_;
		snapshot.player = player_->capture();
		snapshot.inventory = inventory_.items();
		snapshot.world = level_->capture();
		return snapshot;
	}
	void restore(const GameState& state) override {

		if (state.mode != mode() || state.limit != LevelCount || state.level < 1 ||
			state.level > 1000000 || state.viewMode < 0 || state.viewMode > 3 ||
			(LevelCount != 0 && state.level > LevelCount))
			throw std::invalid_argument("Save mode or campaign metadata is invalid");
		state.rules.validate();
		Inventory temporaryInventory;
		temporaryInventory.restoreItems(state.inventory);
		auto temporaryPlayer = Robot::restore(state.player);
		if (state.rules.has(BlockUpgrades) && state.player.abilities.size() == 4 &&
			state.player.upgradePoints != 0)
			throw std::invalid_argument("Unusable upgrade points");
		if (temporaryPlayer->isEnemy() || !temporaryPlayer->isAlive())
			throw std::invalid_argument("Invalid saved player");
		auto temporaryLevel = std::make_unique<Level>(state.world, *temporaryPlayer, logger_);

		inventory_ = std::move(temporaryInventory);
		temporaryPlayer->setInventory(&inventory_);
		player_.swap(temporaryPlayer);
		level_ = std::move(temporaryLevel);
		rules_ = state.rules;
		abilityUsed_ = state.abilityUsed;
		levelNumber_ = state.level;
		viewMode_ = state.viewMode;
		won_ = false;
	}
	const Level& world() const override { return *level_; }
	const Robot& player() const override { return *player_; }
	const Inventory& inventory() const override { return inventory_; }
	Rules rules() const override { return rules_; }
	int levelNumber() const override { return levelNumber_; }
	int levelLimit() const override { return LevelCount; }
	int viewMode() const override { return viewMode_; }
	bool won() const override { return won_; }
	bool lost() const override { return level_->playerDead(); }
	std::string mode() const override {
		if constexpr (LevelCount == 0) return "endless";
		return Generator::mode();
	}
private:
	Generator generator_;
	Rules rules_;
	Logger* logger_;
	bool abilityUsed_ = false;
	std::unique_ptr<Level> buildLevel(int number) {
		auto data = generator_.generate(number);
		for (auto& unit : data.enemies) {
			int bonus = rules_.difficulty - 1;
			unit.robot.attack += 3 * bonus;
			unit.robot.maxHealth += 15 * bonus;
			unit.robot.health += 15 * bonus;
		}
		return std::make_unique<Level>(data, *player_, logger_);
	}
	Inventory inventory_;
	std::unique_ptr<Robot> player_;
	std::unique_ptr<Level> level_;
	int levelNumber_ = 1;
	int viewMode_ = 0;
	bool won_ = false;
};
