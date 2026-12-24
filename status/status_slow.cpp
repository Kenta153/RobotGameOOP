#include "status_slow.h"

StatusSlow::StatusSlow(int turns) : turns_(turns) { RequirePositive(turns); }

StatusKind StatusSlow::Kind() const { return StatusKind::kSlow; }

const char* StatusSlow::Name() const { return "Slow"; }

bool StatusSlow::CanMove() const { return false; }

void StatusSlow::OnTurnEnd(Robot*) { if (turns_ > 0) --turns_; }

int StatusSlow::Amount() const { return turns_; }

void StatusSlow::Merge(const IStatus& other) {
	IncreaseAmount(turns_, other.Amount());
}

bool StatusSlow::IsExpired() const { return turns_ <= 0; }
