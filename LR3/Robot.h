#pragma once
#include <string>
#include <vector>
#include <memory>
#include "RobotState.h"

class Ability;
class GameField;
class Status;
class Inventory;

class Robot {
public:
	Robot(const std::string& name, int hp, int atk, int energy, int expToRankUp);
	~Robot();
	Robot(const Robot&) = delete;
	Robot& operator=(const Robot&) = delete;

	const std::string& getName() const;
	int getHealth() const;
	int getMaxHealth() const;
	int getAttack() const;
	int getEnergy() const;
	int getMaxEnergy() const;
	int getExperience() const;
	int getExperienceToRankUp() const;
	int getRank() const;
	int getUpgradePoints() const;
	int getAttackBoostTurns() const;

	bool isEnemy() const;
	void setIsEnemy(bool value);
	bool isAlive() const;
	bool canMove() const;

	void setHealth(int value);
	void setMaxHealth(int value);
	void setAttack(int value);
	void setEnergy(int value);
	void setMaxEnergy(int value);
	void setExperience(int value);
	void setExperienceToRankUp(int value);

	void interact(Robot& other);
	void takeDamage(int damage);
	void restoreEnergy(int amount);
	void gainExperience(int amount);
	void spendUpgradePoint();
	void giveAttackBoost(int amount, int turns);
	void setInventory(Inventory* inventory);
	void prepareForNextLevel(bool keepStatuses = false);
	void setRankForGeneration(int rank);
	RobotState capture() const;
	static std::unique_ptr<Robot> restore(const RobotState& state);

	int getAbilityCount() const;
	Ability* getAbility(int index) const;
	bool hasAbility(int type) const;
	void addAbility(std::unique_ptr<Ability> ability);
	bool useAbility(int index);
	bool useAbility(int index, GameField& field);
	bool useAbility(int index, GameField& field, int x, int y);

	void addStatus(std::unique_ptr<Status> status);
	void processStatuses();
	std::string getStatusText() const;

private:
	void rankUp();
	void removeFinishedStatuses();
	bool canActivate(Ability* ability);
	void chargeFor(Ability* ability);

	std::string name_;
	int health_;
	int maxHealth_;
	int attack_;
	int energy_;
	int maxEnergy_;
	int experience_;
	int experienceToRankUp_;
	int rank_;
	int upgradePoints_;
	int attackBonus_;
	int attackBoostTurns_;
	Inventory* inventory_;
	bool isEnemy_;
	std::vector<std::unique_ptr<Ability>> abilities_;
	std::vector<std::unique_ptr<Status>> statuses_;
};
