#include "robot.h"

#include <algorithm>
#include <stdexcept>
#include <limits>

#include "skills/skill_factory.h"
#include "status/status_factory.h"

Robot::Robot(Team team, int max_health, int attack_points, int max_energy,
	int experience_for_next_rank, bool is_player)
	: team_(team),
	health_(max_health, max_health),
	attack_points_(attack_points),
	energy_(max_energy, max_energy),
	experience_(experience_for_next_rank, 0),
	rank_(kInitialRank) {
	if (team != Team::kPlayer && team != Team::kEnemy) {
		throw std::invalid_argument("Invalid team");
	}
	if (attack_points <= 0 || attack_points > BoundedValue::kMaxValue) {
		throw std::invalid_argument("Invalid attack power");
	}
	if (is_player) {
		if (team != Team::kPlayer) throw std::invalid_argument("Invalid player team");
		inventory_ = new Inventory();
	}
}

Robot::~Robot() {
	for (ISkill* skill : skills_) delete skill;
	for (IStatus* status : statuses_) delete status;
	delete inventory_;
}

Team Robot::GetTeam() const { return team_; }

bool Robot::IsHostileTo(const Robot& other) const { return team_ != other.team_; }

bool Robot::IsAlive() const { return !health_.IsEmpty(); }

bool Robot::NeedsHealing() const { return IsAlive() && !health_.IsFull(); }

int Robot::Health() const { return health_.Current(); }

int Robot::MaxHealth() const { return health_.Maximum(); }

int Robot::AttackPower() const {
	int power = attack_points_;
	for (const IStatus* status : statuses_) {
		power += status->AttackBonus();
	}
	return power;
}

int Robot::BaseAttackPower() const { return attack_points_; }

int Robot::Energy() const { return energy_.Current(); }

int Robot::MaxEnergy() const { return energy_.Maximum(); }

int Robot::Experience() const { return experience_.Current(); }

int Robot::ExperienceForNextRank() const { return experience_.Maximum(); }

int Robot::Rank() const { return rank_; }

int Robot::PendingUpgrades() const { return pending_upgrades_; }

int Robot::SkillCount() const { return static_cast<int>(skills_.size()); }

const ISkill& Robot::SkillAt(int index) const { return *skills_.at(index); }

bool Robot::CanInteractWith(const Robot& target) const {
	if (this == &target || !IsAlive() || !target.IsAlive()) {
		return false;
	}
	return IsHostileTo(target) || target.NeedsHealing();
}

void Robot::Interact(Robot& target) {
	if (!CanInteractWith(target)) {
		throw std::logic_error("Interaction with this robot is impossible");
	}
	if (IsHostileTo(target)) {
		Attack(target);
	} else {
		GainExperience(target.Heal(HealPower()));
	}
}

void Robot::Attack(Robot& target, int bonus_damage) {
	if (!IsAlive() || !target.IsAlive() || this == &target) {
		return;
	}
	if (bonus_damage < 0 || bonus_damage > BoundedValue::kMaxValue) {
		throw std::invalid_argument("Invalid damage bonus");
	}
	int reward = target.TakeDamage(AttackPower() + bonus_damage);
	if (!target.IsAlive()) reward += kKillExperienceBonus;
	GainExperience(reward);
}

int Robot::TakeDamage(int amount) {
	if (amount < 0) throw std::invalid_argument("Damage must not be negative");
	for (IStatus* status : statuses_) {
		amount = status->OnDamageGet(this, amount);
	}
	if (!processing_turn_end_) {
		RemoveExpiredStatuses();
	}
	return health_.Decrease(amount);
}

int Robot::Heal(int amount) { return health_.Increase(amount); }

bool Robot::TrySpendEnergy(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Energy cost cannot be negative");
	}
	if (amount > energy_.Current()) {
		return false;
	}
	energy_.Decrease(amount);
	return true;
}

void Robot::RestoreEnergy(int amount) { energy_.Increase(amount); }

void Robot::GainExperience(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Experience cannot be negative");
	}
	int remaining = amount;
	while (remaining > 0 && rank_ < std::numeric_limits<int>::max()) {
		const int to_next_rank = experience_.Maximum() - experience_.Current();
		if (remaining < to_next_rank) {
			experience_.Increase(remaining);
			return;
		}
		remaining -= to_next_rank;
		RankUp();
	}
}

void Robot::PromoteToRank(int target_rank) {
	if (target_rank < rank_) throw std::invalid_argument("Cannot decrease robot rank");
	if (target_rank == rank_) return;
	GrowRankStats(target_rank - rank_);
	rank_ = target_rank;
	pending_upgrades_ = 0;
}

void Robot::RestoreState(int health, int energy, int experience, int rank, int pending_upgrades) {
	if (!skills_.empty() || !statuses_.empty()) {
		throw std::logic_error("Restore robot state before adding skills and statuses");
	}
	if (health <= 0 || health > MaxHealth() || energy < 0 || energy > MaxEnergy() ||
		experience < 0 || experience >= ExperienceForNextRank() ||
		rank < 1 || pending_upgrades < 0 || pending_upgrades >= rank) {
		throw std::invalid_argument("Invalid robot state");
	}
	health_.SetCurrent(health);
	energy_.SetCurrent(energy);
	experience_.SetCurrent(experience);
	rank_ = rank;
	pending_upgrades_ = pending_upgrades;
}

void Robot::RankUp() {
	++rank_;
	if (inventory_) ++pending_upgrades_;
	GrowRankStats(1);
}

void Robot::GrowRankStats(int rank_count) {
	const int max_value = BoundedValue::kMaxValue;
	const int count = std::min(rank_count, max_value);
	health_.GrowMaximum(count * kHealthPerRank);
	energy_.GrowMaximum(count * kEnergyPerRank);
	attack_points_ = std::min(max_value, attack_points_ + count * kAttackPerRank);

	int next_experience = experience_.Maximum();
	for (int rank = 0; rank < count && next_experience < max_value; ++rank) {
		next_experience = NextRankExperience(next_experience);
	}
	experience_.ResetWithMaximum(next_experience);
}

int Robot::NextRankExperience(int current_maximum) const {
	int next_experience = current_maximum * kExperienceGrowthPercent / kPercentBase;
	if (next_experience <= current_maximum) {
		next_experience = current_maximum + 1;
	}
	return std::min(BoundedValue::kMaxValue, next_experience);
}

void Robot::SpendUpgradeOnSkill(SkillKind kind) {
	if (!inventory_ || pending_upgrades_ <= 0) {
		throw std::logic_error("No pending rank upgrades available");
	}
	const int index = FindSkillIndex(kind);
	if (index < 0 || !skills_[index]->CanUpgrade()) {
		throw std::invalid_argument("Skill cannot be upgraded");
	}
	skills_[index]->UpgradeSkill();
	--pending_upgrades_;
}

void Robot::SpendUpgradeToLearn(SkillKind kind) {
	if (!inventory_ || pending_upgrades_ <= 0) {
		throw std::logic_error("No pending rank upgrades available");
	}
	--pending_upgrades_;
	try {
		AddSkill(kind);
	} catch (...) {
		++pending_upgrades_;
		throw;
	}
}

void Robot::ClearPendingUpgrades() { pending_upgrades_ = 0; }

int Robot::HealPower() const {
	return std::max(kMinHealPower, AttackPower() / kHealAttackDivisor);
}

void Robot::AddSkill(SkillKind kind, int upgrade_level) {
	if (upgrade_level < 0 || FindSkill(kind)) {
		throw std::invalid_argument("Invalid or duplicate skill");
	}
	if (inventory_) {
		int spent = SkillCount();
		for (const ISkill* skill : skills_) {
			spent += skill->UpgradeLevel();
		}
		if (upgrade_level >= rank_ - pending_upgrades_ - spent) {
			throw std::invalid_argument("Not enough rank upgrades to learn skill");
		}
	} else if (team_ != Team::kEnemy || !skills_.empty() || upgrade_level != 0 ||
		(kind != SkillKind::kHeal && kind != SkillKind::kTeleport)) {
		throw std::invalid_argument("Invalid computer robot skill");
	}

	SkillFactory factory;
	ISkill* skill = factory.Create(kind, upgrade_level);
	try {
		skills_.push_back(skill);
	} catch (...) {
		delete skill;
		throw;
	}
}

bool Robot::UseSkill(SkillKind kind, GameField& field, ISkillParamProvider& provider) {
	const int index = FindSkillIndex(kind);
	if (!IsAlive() || index < 0 || !NotifySkillUse()) return false;
	return skills_[index]->ApplySkill(*this, field, provider);
}

int Robot::FindSkillIndex(SkillKind kind) const {
	for (int index = 0; index < SkillCount(); ++index) {
		if (skills_[index]->Kind() == kind) return index;
	}
	return -1;
}

const ISkill* Robot::FindSkill(SkillKind kind) const {
	const int index = FindSkillIndex(kind);
	return index < 0 ? nullptr : skills_[index];
}

const char* Robot::AddStatus(StatusKind kind, int amount, int bonus) {
	StatusFactory factory;
	IStatus* status = factory.Create(kind, amount, bonus);
	const char* name = status->Name();
	StoreStatus(status);
	return name;
}

void Robot::StoreStatus(IStatus* status) {
	for (IStatus* existing : statuses_) {
		if (existing->Kind() == status->Kind()) {
			try {
				existing->Merge(*status);
			} catch (...) {
				delete status;
				throw;
			}
			delete status;
			return;
		}
	}
	try {
		statuses_.push_back(status);
	} catch (...) {
		delete status;
		throw;
	}
	try {
		status->OnStatusGet(this);
	} catch (...) {
		statuses_.pop_back();
		delete status;
		throw;
	}
	RemoveExpiredStatuses();
}

bool Robot::NotifySkillUse() {
	bool allowed = true;
	for (IStatus* status : statuses_) {
		if (!status->OnSkillUse(this)) {
			allowed = false;
		}
	}
	RemoveExpiredStatuses();
	return allowed;
}

bool Robot::CanMove() const {
	for (const IStatus* status : statuses_) {
		if (!status->CanMove()) {
			return false;
		}
	}
	return true;
}

void Robot::NotifyTurnEnd() {
	processing_turn_end_ = true;
	try {
		for (IStatus* status : statuses_) {
			if (IsAlive() && !status->IsExpired()) status->OnTurnEnd(this);
		}
	} catch (...) {
		processing_turn_end_ = false;
		RemoveExpiredStatuses();
		throw;
	}
	processing_turn_end_ = false;
	RemoveExpiredStatuses();
}

void Robot::PrepareForNextLevel(bool keep_statuses) {
	energy_.Increase(energy_.Maximum());
	if (!keep_statuses) {
		for (IStatus* status : statuses_) {
			delete status;
		}
		statuses_.clear();
	}
}

Inventory* Robot::GetInventory() { return inventory_; }

const Inventory* Robot::GetInventory() const { return inventory_; }

int Robot::StatusCount() const { return static_cast<int>(statuses_.size()); }

const IStatus& Robot::StatusAt(int index) const { return *statuses_.at(index); }

void Robot::RemoveExpiredStatuses() {
	for (auto it = statuses_.begin(); it != statuses_.end();) {
		if ((*it)->IsExpired()) {
			delete *it;
			it = statuses_.erase(it);
		} else {
			++it;
		}
	}
}
