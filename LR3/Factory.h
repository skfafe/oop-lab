#pragma once
#include <memory>

class Ability;
class Status;
class Factory {
public:
	static std::unique_ptr<Ability> makeAbility(int type);
	static std::unique_ptr<Status> makeStatus(int type, int value, bool fresh = false);
};
