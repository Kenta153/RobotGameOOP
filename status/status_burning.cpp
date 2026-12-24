#include "status_burning.h"

#include "../robot.h"

StatusBurning::StatusBurning(int turns) : turns_(turns) { RequirePositive(turns); }

StatusKind StatusBurning::Kind() const { return StatusKind::kBurning; }

const char* StatusBurning::Name() const { return "Burning"; }

void StatusBurning::OnTurnEnd(Robot* owner) {
	owner->TakeDamage(kDamagePerTurn);
	if (turns_ > 0) --turns_;
}

int StatusBurning::Amount() const { return turns_; }

void StatusBurning::Merge(const IStatus& other) {
	IncreaseAmount(turns_, other.Amount());
}

bool StatusBurning::IsExpired() const { return turns_ <= 0; }
