#include <stdexcept>
#include "Inventory.h"
#include "Robot.h"

void Inventory::addItem(int type) {
	if (type >= 1 && type <= 3 && items_.size() < 1000) items_.push_back(type);
}

const std::vector<int>& Inventory::items() const { return items_; }
void Inventory::restoreItems(const std::vector<int>& items) {
	if (items.size() > 1000) throw std::invalid_argument("Too many items");
	for (int t : items)
		if (t < 1 || t > 3) throw std::invalid_argument("Bad item in save");
	items_ = items;
}

int Inventory::getCount() const { return static_cast<int>(items_.size()); }

int Inventory::getItem(int index) const {
	if (index < 0 || index >= getCount()) return 0;
	return items_[index];
}

const char* Inventory::getItemName(int type) const {
	if (type == 1) return "Repair kit (+30 HP)";
	if (type == 2) return "Battery (+25 energy)";
	if (type == 3) return "Attack booster (+5 ATK, 3 turns)";
	return "Unknown";
}

bool Inventory::useItem(int index, Robot& player) {
	int type = getItem(index);
	if (type == 0 || !player.isAlive()) return false;
	if (type == 1) {
		if (player.getHealth() == player.getMaxHealth()) return false;
		player.setHealth(player.getHealth() + 30);
	} else if (type == 2) {
		if (player.getEnergy() == player.getMaxEnergy()) return false;
		player.restoreEnergy(25);
	} else {
		player.giveAttackBoost(5, 3);
	}
	items_.erase(items_.begin() + index);
	return true;
}
