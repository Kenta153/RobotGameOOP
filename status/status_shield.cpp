#include "status_shield.h"

#include <algorithm>
#include <stdexcept>

StatusShield::StatusShield(int amount) : amount_(amount) { RequirePositive(amount); }

StatusKind StatusShield::Kind() const { return StatusKind::kShield; }

const char* StatusShield::Name() const { return "Shield"; }

int StatusShield::OnDamageGet(Robot*, int damage) {
	if (damage < 0) throw std::invalid_argument("Damage must not be negative");
	const int absorbed = std::min(amount_, damage);
	amount_ -= absorbed;
	return damage - absorbed;
}

int StatusShield::Amount() const { return amount_; }

void StatusShield::Merge(const IStatus& other) {
	IncreaseAmount(amount_, other.Amount());
}

bool StatusShield::IsExpired() const { return amount_ <= 0; }
