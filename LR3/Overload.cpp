#include "Overload.h"

Overload::Overload() : active_(true) {}
const char* Overload::getName() const { return "Overload"; }
int Overload::getType() const { return 2; }
int Overload::getValue() const { return active_ ? 1 : 0; }
void Overload::addValue(int value) { if (value < 0) active_ = false; }
void Overload::endTurn(Robot&) {}
bool Overload::isFinished() const { return !active_; }
