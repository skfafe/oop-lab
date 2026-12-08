#pragma once

enum class AbilityTarget { Self, Area, Position };

class Ability {
public:
	virtual ~Ability() = 0;
	virtual const char* getName() const = 0;
	virtual int getType() const = 0;
	virtual int getLevel() const = 0;
	virtual int getCost() const = 0;
	virtual AbilityTarget getTargetType() const = 0;
	virtual void upgrade() = 0;
};

inline Ability::~Ability() {}
