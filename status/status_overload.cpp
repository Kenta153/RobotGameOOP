#include "status_overload.h"

StatusKind StatusOverload::Kind() const { return StatusKind::kOverload; }

const char* StatusOverload::Name() const { return "Overload"; }

bool StatusOverload::OnSkillUse(Robot*) {
	is_used_ = true;
	return false;
}

bool StatusOverload::IsExpired() const { return is_used_; }
int StatusOverload::Amount() const { return 1; }
