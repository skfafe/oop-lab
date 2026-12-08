#include "Shield.h"
#include <algorithm>

Shield::Shield(int protection) : protection_(std::max(1, protection)) {}
const char* Shield::getName() const { return "Shield"; }
int Shield::getType() const { return 4; }
int Shield::getValue() const { return protection_; }
void Shield::addValue(int value) { protection_ = std::max(0, protection_ + value); }
void Shield::endTurn(Robot&) {}
bool Shield::isFinished() const { return protection_ <= 0; }
