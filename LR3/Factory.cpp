#include "Factory.h"
#include "AroundHit.h"
#include "RangeHit.h"
#include "Healing.h"
#include "Teleportation.h"
#include "Burning.h"
#include "Slowdown.h"
#include "Overload.h"
#include "Shield.h"
#include <stdexcept>

std::unique_ptr<Ability> Factory::makeAbility(int type) {
	switch (type) {
	case 1: return std::make_unique<AroundHit>();
	case 2: return std::make_unique<RangeHit>();
	case 3: return std::make_unique<Healing>();
	case 4: return std::make_unique<Teleportation>();
	default: throw std::invalid_argument("Invalid ability type");
	}
}

std::unique_ptr<Status> Factory::makeStatus(int type, int value, bool fresh) {
	if (value <= 0 || value > 100000) throw std::invalid_argument("Invalid status value");
	switch (type) {
	case 1: return std::make_unique<Slowdown>(value, fresh);
	case 2: if (value != 1) throw std::invalid_argument("Invalid overload value");
			return std::make_unique<Overload>();
	case 3: return std::make_unique<Burning>(value);
	case 4: return std::make_unique<Shield>(value);
	default: throw std::invalid_argument("Invalid stored status");
	}
}
