#include "status_attack_boost.h"

#include <algorithm>
#include <stdexcept>

StatusAttackBoost::StatusAttackBoost(int bonus, int turns) : bonus_(bonus), turns_(turns) {
	if (bonus <= 0 || bonus > kMaxBonus) throw std::invalid_argument("Invalid attack bonus");
	RequirePositive(turns);
}

StatusKind StatusAttackBoost::Kind() const { return StatusKind::kAttackBoost; }

const char* StatusAttackBoost::Name() const { return "Attack boost"; }

void StatusAttackBoost::OnTurnEnd(Robot*) { if (turns_ > 0) --turns_; }

int StatusAttackBoost::AttackBonus() const { return bonus_; }

int StatusAttackBoost::Amount() const { return turns_; }

void StatusAttackBoost::Merge(const IStatus& other) {
	IncreaseAmount(turns_, other.Amount());
	bonus_ = std::max(bonus_, other.AttackBonus());
}

bool StatusAttackBoost::IsExpired() const { return turns_ <= 0; }
