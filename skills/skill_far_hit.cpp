#include "skill_far_hit.h"

#include "../field/game_field.h"
#include "../robot.h"

const char* SkillFarHit::Name() const { return kName; }

SkillKind SkillFarHit::Kind() const { return SkillKind::kFarHit; }

bool SkillFarHit::ApplySkill(Robot& caster, GameField& field, ISkillParamProvider& provider) {
	const Position caster_position = field.PositionOf(caster);
	const Position target_position = provider.RequestTarget(*this);
	if (!field.IsInside(target_position)) return false;

	const long long distance = caster_position.DistanceTo(target_position);
	if (distance < 1 || distance > kRange) {
		return false;
	}
	Robot* target = field.OccupantAt(target_position);
	if (target == nullptr || !target->IsAlive() ||
		!caster.TrySpendEnergy(kEnergyCost)) {
		return false;
	}
	caster.Attack(*target, upgrade_level_ * kDamageUpgrade);
	if (target->IsAlive()) {
		target->AddStatus(StatusKind::kBurning, kBurningTurns);
	}
	return true;
}

int SkillFarHit::Range() const { return kRange; }

void SkillFarHit::UpgradeSkill() {
	if (CanUpgrade()) ++upgrade_level_;
}

bool SkillFarHit::CanUpgrade() const {
	return upgrade_level_ < BoundedValue::kMaxValue / kDamageUpgrade;
}

int SkillFarHit::UpgradeLevel() const { return upgrade_level_; }
