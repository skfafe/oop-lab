#pragma once
#include <string>

enum class CommandType {
	Up, Down, Left, Right, Ability1, Ability2, Ability3, Ability4,
	Inventory, UseItem, View, EndTurn, Save, Load, Menu, ChooseAbility,
	Invalid
};
struct Command {
	CommandType type = CommandType::Invalid;
	int x = 0, y = 0;
	int index = 0;
};
