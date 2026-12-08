#pragma once
#include "AbilityState.h"
#include "StatusState.h"
#include <vector>
#include <string>

struct RobotState {
	std::string name;
	int health = 0, maxHealth = 0, attack = 0, energy = 0, maxEnergy = 0;
	int experience = 0, experienceToRank = 0, rank = 1, upgradePoints = 0;
	int attackBonus = 0, boostTurns = 0;
	bool enemy = false;
	std::vector<AbilityState> abilities;
	std::vector<StatusState> statuses;
};
