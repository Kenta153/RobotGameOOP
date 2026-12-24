#include "item_attack.h"

#include "../robot.h"

const char* ItemAttack::Name() const { return "Attack booster"; }

void ItemAttack::OnUse(Robot* owner) {
	owner->AddStatus(StatusKind::kAttackBoost, kAttackTurns, kAttackBonus);
}
