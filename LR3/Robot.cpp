#include "Robot.h"
#include "Ability.h"
#include "SelfAbility.h"
#include "AreaAbility.h"
#include "TargetAbility.h"
#include "Status.h"
#include "Inventory.h"
#include "Factory.h"
#include "Slowdown.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

Robot::Robot(const std::string& name, int hp, int atk, int energy, int expToRankUp)
	: name_(name), health_(hp), maxHealth_(hp), attack_(atk),
	  energy_(energy), maxEnergy_(energy), experience_(0),
	  experienceToRankUp_(expToRankUp), rank_(1), upgradePoints_(0), attackBonus_(0), attackBoostTurns_(0),
	  inventory_(nullptr), isEnemy_(false) {
	if (hp <= 0 || atk <= 0 || energy <= 0 || expToRankUp <= 0) {
		throw std::invalid_argument("Invalid initial robot characteristics");
	}
}

Robot::~Robot() = default;

const std::string& Robot::getName() const { return name_; }
int Robot::getHealth() const { return health_; }
int Robot::getMaxHealth() const { return maxHealth_; }
int Robot::getAttack() const { return attack_ + attackBonus_; }
int Robot::getEnergy() const { return energy_; }
int Robot::getMaxEnergy() const { return maxEnergy_; }
int Robot::getExperience() const { return experience_; }
int Robot::getExperienceToRankUp() const { return experienceToRankUp_; }
int Robot::getRank() const { return rank_; }
int Robot::getUpgradePoints() const { return upgradePoints_; }
int Robot::getAttackBoostTurns() const { return attackBoostTurns_; }
bool Robot::isEnemy() const { return isEnemy_; }
void Robot::setIsEnemy(bool value) { isEnemy_ = value; }
bool Robot::isAlive() const { return health_ > 0; }

bool Robot::canMove() const {
	for (const auto& status : statuses_) {
		if (status->getType() == 1 && !status->isFinished()) return false;
	}
	return true;
}

void Robot::setHealth(int value) { health_ = std::clamp(value, 0, maxHealth_); }

void Robot::setMaxHealth(int value) {
	if (value <= 0) throw std::invalid_argument("Max health must be positive");
	maxHealth_ = value;
	if (health_ > maxHealth_) health_ = maxHealth_;
}

void Robot::setAttack(int value) {
	if (value <= 0) throw std::invalid_argument("Attack must be positive");
	attack_ = value;
}

void Robot::setEnergy(int value) { energy_ = std::clamp(value, 0, maxEnergy_); }

void Robot::setMaxEnergy(int value) {
	if (value <= 0) throw std::invalid_argument("Max energy must be positive");
	maxEnergy_ = value;
	if (energy_ > maxEnergy_) energy_ = maxEnergy_;
}

void Robot::setExperience(int value) {
	if (value < 0) throw std::invalid_argument("Experience cannot be negative");
	experience_ = value;
}

void Robot::setExperienceToRankUp(int value) {
	if (value <= 0) throw std::invalid_argument("Experience to rank up must be positive");
	experienceToRankUp_ = value;
}

void Robot::interact(Robot& other) {
	if (!isAlive() || !other.isAlive()) return;
	if (isEnemy_ != other.isEnemy_) other.takeDamage(getAttack());
	else other.setHealth(other.getHealth() + attack_);
}

void Robot::takeDamage(int damage) {
	if (damage <= 0 || !isAlive()) return;
	for (const auto& status : statuses_) {
		if (status->getType() == 4 && !status->isFinished()) {
			int blocked = std::min(damage, status->getValue());
			status->addValue(-blocked);
			damage -= blocked;
			break;
		}
	}
	setHealth(health_ - damage);
}

void Robot::restoreEnergy(int amount) {
	if (amount > 0) setEnergy(energy_ + std::min(amount, maxEnergy_ - energy_));
}

void Robot::gainExperience(int amount) {
	if (amount <= 0) return;
	long long total = static_cast<long long>(experience_) + amount;
	while (total >= experienceToRankUp_ && rank_ < 1000) {
		total -= experienceToRankUp_;
		rankUp();
	}
	experience_ = static_cast<int>(total % experienceToRankUp_);
}

void Robot::rankUp() {
	++rank_;
	++upgradePoints_;
	setMaxHealth(maxHealth_ + 10);
	setHealth(maxHealth_);
	setMaxEnergy(maxEnergy_ + 5);
	setEnergy(maxEnergy_);
	setAttack(attack_ + 2);
}

void Robot::setInventory(Inventory* inventory) { inventory_ = inventory; }

void Robot::giveAttackBoost(int amount, int turns) {
	if (amount > 0 && turns > 0) {
		attackBonus_ += amount;
		attackBoostTurns_ = turns;
	}
}

void Robot::spendUpgradePoint() {
	if (upgradePoints_ > 0) --upgradePoints_;
}

int Robot::getAbilityCount() const { return static_cast<int>(abilities_.size()); }

Ability* Robot::getAbility(int index) const {
	if (index < 0 || index >= getAbilityCount()) return nullptr;
	return abilities_[index].get();
}

bool Robot::hasAbility(int type) const {
	for (const auto& ability : abilities_) {
		if (ability->getType() == type) return true;
	}
	return false;
}

void Robot::addAbility(std::unique_ptr<Ability> ability) {
	if (!ability || hasAbility(ability->getType())) return;
	abilities_.push_back(std::move(ability));
}

bool Robot::canActivate(Ability* ability) {
	if (ability == nullptr || !isAlive()) return false;
	for (const auto& status : statuses_) {
		if (status->getType() == 2 && !status->isFinished()) {
			status->addValue(-1);
			removeFinishedStatuses();
			return false;
		}
	}
	return energy_ >= ability->getCost();
}

void Robot::chargeFor(Ability* ability) {
	setEnergy(energy_ - ability->getCost());
}

bool Robot::useAbility(int index) {
	auto* ability = dynamic_cast<SelfAbility*>(getAbility(index));
	if (!ability || !canActivate(ability)) return false;
	if (!ability->use(*this)) return false;
	chargeFor(ability);
	return true;
}

bool Robot::useAbility(int index, GameField& field) {
	auto* ability = dynamic_cast<AreaAbility*>(getAbility(index));
	if (!ability || !canActivate(ability)) return false;
	if (!ability->use(*this, field)) return false;
	chargeFor(ability);
	return true;
}

bool Robot::useAbility(int index, GameField& field, int x, int y) {
	auto* ability = dynamic_cast<TargetAbility*>(getAbility(index));
	if (!ability || !canActivate(ability)) return false;
	if (!ability->use(*this, field, x, y)) return false;
	chargeFor(ability);
	return true;
}

void Robot::addStatus(std::unique_ptr<Status> status) {
	if (!status) return;
	if (status->getType() == 5) {
		if (inventory_) inventory_->addItem(status->getValue());
		return;
	}
	for (const auto& current : statuses_) {
		if (current->getType() == status->getType()) {
			if (status->getType() != 2) current->addValue(status->getValue());
			return;
		}
	}
	statuses_.push_back(std::move(status));
}

void Robot::removeFinishedStatuses() {
	statuses_.erase(std::remove_if(statuses_.begin(), statuses_.end(),
		[](const std::unique_ptr<Status>& status) { return status->isFinished(); }),
		statuses_.end());
}

void Robot::processStatuses() {
	for (const auto& status : statuses_) {
		if (!status->isFinished()) status->endTurn(*this);
	}
	removeFinishedStatuses();
	if (attackBoostTurns_ > 0) {
		--attackBoostTurns_;
		if (attackBoostTurns_ == 0) attackBonus_ = 0;
	}
}

std::string Robot::getStatusText() const {
	std::string text;
	for (const auto& status : statuses_) {
		if (status->isFinished()) continue;
		if (!text.empty()) text += ", ";
		text += status->getName();
		text += "(" + std::to_string(status->getValue()) + ")";
	}
	return text.empty() ? "none" : text;
}

void Robot::prepareForNextLevel(bool keepStatuses) {
	if (!keepStatuses) statuses_.clear();
	energy_ = maxEnergy_;
	attackBonus_ = 0;
	attackBoostTurns_ = 0;
}

void Robot::setRankForGeneration(int rank) {
	if (rank < 1 || rank > 50) throw std::invalid_argument("Bad enemy rank");
	int delta = rank - 1;
	rank_ = rank;
	maxHealth_ += 10 * delta;
	health_ = maxHealth_;
	attack_ += 2 * delta;
	maxEnergy_ += 5 * delta;
	energy_ = maxEnergy_;
	experience_ = 0;
	upgradePoints_ = 0;
}

RobotState Robot::capture() const {
	RobotState snapshot;
	snapshot.name = name_;
	snapshot.health = health_;
	snapshot.maxHealth = maxHealth_;
	snapshot.attack = attack_;
	snapshot.energy = energy_;
	snapshot.maxEnergy = maxEnergy_;
	snapshot.experience = experience_;
	snapshot.experienceToRank = experienceToRankUp_;
	snapshot.rank = rank_;
	snapshot.upgradePoints = upgradePoints_;
	snapshot.attackBonus = attackBonus_;
	snapshot.boostTurns = attackBoostTurns_;
	snapshot.enemy = isEnemy_;
	for (const auto& a : abilities_)
		snapshot.abilities.push_back({a->getType(), a->getLevel()});
	for (const auto& status : statuses_) {
		if (status->isFinished()) continue;
		bool fresh = false;
		if (auto* slow = dynamic_cast<const Slowdown*>(status.get())) fresh = slow->isFresh();
		snapshot.statuses.push_back({status->getType(), status->getValue(), fresh});
	}
	return snapshot;
}

std::unique_ptr<Robot> Robot::restore(const RobotState& snapshot) {
	if (snapshot.name.empty() || snapshot.name.size() > 64 || snapshot.maxHealth < 1 ||
		snapshot.maxHealth > 100000 ||
		snapshot.health < 0 || snapshot.health > snapshot.maxHealth || snapshot.attack < 1 ||
			snapshot.attack > 2000000 ||
		snapshot.maxEnergy < 1 || snapshot.maxEnergy > 100000 || snapshot.energy < 0 ||
			snapshot.energy > snapshot.maxEnergy ||
		snapshot.experience < 0 || snapshot.experienceToRank < 1 || snapshot.experienceToRank > 1000000 ||
		snapshot.experience >= snapshot.experienceToRank || snapshot.rank < 1 || snapshot.rank > 1000 ||
		snapshot.upgradePoints < 0 || snapshot.upgradePoints > 1000 || snapshot.attackBonus < 0 ||
		snapshot.attackBonus > 100000 || snapshot.boostTurns < 0 || snapshot.boostTurns > 1000 ||
		(snapshot.boostTurns == 0 && snapshot.attackBonus != 0) ||
		snapshot.abilities.size() > 4 || snapshot.statuses.size() > 4) {
		throw std::invalid_argument("Invalid robot saved state");
	}
	auto result = std::make_unique<Robot>(snapshot.name, snapshot.maxHealth, snapshot.attack,
		snapshot.maxEnergy, snapshot.experienceToRank);
	result->health_ = snapshot.health;
	result->energy_ = snapshot.energy;
	result->experience_ = snapshot.experience;
	result->rank_ = snapshot.rank;
	result->upgradePoints_ = snapshot.upgradePoints;
	result->attackBonus_ = snapshot.attackBonus;
	result->attackBoostTurns_ = snapshot.boostTurns;
	result->isEnemy_ = snapshot.enemy;
	for (const auto& a : snapshot.abilities) {
		if (a.level < 1 || a.level > 1000 || result->hasAbility(a.type))
			throw std::invalid_argument("Invalid ability in save");
		auto ptr = Factory::makeAbility(a.type);
		for (int i = 1; i < a.level; ++i) ptr->upgrade();
		result->addAbility(std::move(ptr));
	}
	for (const auto& st : snapshot.statuses) {
		for (const auto& old : result->statuses_) {
			if (old->getType() == st.type)
				throw std::invalid_argument("Duplicate status in save");
		}
		if (st.type != 1 && st.fresh) throw std::invalid_argument("Invalid status flag");
		result->addStatus(Factory::makeStatus(st.type, st.value, st.fresh));
	}
	return result;
}
