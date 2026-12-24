#include "skill_heal.h"

#include "../robot.h"

const char* SkillHeal::Name() const { return kName; }

SkillKind SkillHeal::Kind() const { return SkillKind::kHeal; }

bool SkillHeal::ApplySkill(Robot& caster, GameField&, ISkillParamProvider&) {
	if (!caster.TrySpendEnergy(kEnergyCost)) {
		return false;
	}
	const int heal_amount = kInitialHeal + upgrade_level_ * kHealUpgrade;
	const int excess = heal_amount - caster.Heal(heal_amount);
	if (excess > 0) {
		caster.AddStatus(StatusKind::kShield, excess);
	}
	return true;
}

int SkillHeal::Range() const { return 0; }

void SkillHeal::UpgradeSkill() {
	if (CanUpgrade()) ++upgrade_level_;
}

bool SkillHeal::CanUpgrade() const {
	return upgrade_level_ < (BoundedValue::kMaxValue - kInitialHeal) / kHealUpgrade;
}

int SkillHeal::UpgradeLevel() const { return upgrade_level_; }
