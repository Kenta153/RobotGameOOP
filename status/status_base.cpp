#include "status_base.h"

#include <algorithm>
#include <stdexcept>

bool StatusBase::OnSkillUse(Robot*) { return true; }

bool StatusBase::CanMove() const { return true; }

void StatusBase::OnTurnEnd(Robot*) {}

int StatusBase::OnDamageGet(Robot*, int damage) { return damage; }

void StatusBase::OnStatusGet(Robot*) {}

int StatusBase::Amount() const { return 0; }

int StatusBase::AttackBonus() const { return 0; }

void StatusBase::Merge(const IStatus&) {}

void StatusBase::RequirePositive(int amount) const {
	if (amount <= 0 || amount > kMaxAmount) throw std::invalid_argument("Invalid status amount");
}

void StatusBase::IncreaseAmount(int& current, int amount) const {
	RequirePositive(amount);
	current += std::min(amount, kMaxAmount - current);
}
