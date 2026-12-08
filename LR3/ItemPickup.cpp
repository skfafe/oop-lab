#include "ItemPickup.h"

ItemPickup::ItemPickup(int itemType) : itemType_(itemType) {}
const char* ItemPickup::getName() const { return "Item pickup"; }
int ItemPickup::getType() const { return 5; }
int ItemPickup::getValue() const { return itemType_; }
void ItemPickup::addValue(int) {}
void ItemPickup::endTurn(Robot&) {}
bool ItemPickup::isFinished() const { return true; }
