#include "skill_teleport.h"

#include "../field/game_field.h"
#include "../robot.h"

const char* SkillTeleport::Name() const { return kName; }

SkillKind SkillTeleport::Kind() const { return SkillKind::kTeleport; }

bool SkillTeleport::ApplySkill(Robot& caster, GameField& field, ISkillParamProvider& provider) {
	const Position caster_position = field.PositionOf(caster);
	const Position target_position = provider.RequestTarget(*this);
	if (!field.IsInside(target_position)) return false;

	const long long distance = caster_position.DistanceTo(target_position);
	if (!caster.CanMove() || distance < 1 || distance > kRange || !field.IsPassable(target_position) ||
		field.IsOccupied(target_position) || !caster.TrySpendEnergy(kInitialEnergyCost - upgrade_level_)) {
		return false;
	}
	return field.MoveRobot(caster, target_position);
}

int SkillTeleport::Range() const { return kRange; }

void SkillTeleport::UpgradeSkill() {
	if (CanUpgrade()) ++upgrade_level_;
}

int SkillTeleport::UpgradeLevel() const { return upgrade_level_; }
