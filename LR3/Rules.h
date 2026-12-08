#pragma once
#include "Random.h"
#include <stdexcept>

enum Modifier { SingleAbility = 1, RandomStatus = 2, KeepStatuses = 4, BlockUpgrades = 8 };

struct Rules {
	int difficulty = 1;
	int modifiers = 0;
	bool has(Modifier flag) const { return (modifiers & flag) != 0; }

	static Rules roll(int difficulty) {
		if (difficulty < 1 || difficulty > 3)
			throw std::invalid_argument("Invalid difficulty");
		Rules rules{difficulty, 0};
		for (int i = 1; i < difficulty; ++i) {
			int flag;
			do { flag = 1 << Random::intInRange(0, 3); } while (rules.modifiers & flag);
			rules.modifiers |= flag;
		}
		return rules;
	}

	void validate() const {
		int count = has(SingleAbility) + has(RandomStatus) + has(KeepStatuses) + has(BlockUpgrades);
		if (difficulty < 1 || difficulty > 3 || modifiers < 0 || modifiers > 15 ||
			count != difficulty - 1) throw std::invalid_argument("Invalid difficulty modifiers");
	}
};
