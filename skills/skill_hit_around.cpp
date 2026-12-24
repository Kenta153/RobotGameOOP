#include "skill_hit_around.h"

#include <vector>

#include "../field/game_field.h"
#include "../robot.h"

const char* SkillHitAround::Name() const { return kName; }

SkillKind SkillHitAround::Kind() const { return SkillKind::kHitAround; }

bool SkillHitAround::ApplySkill(Robot& caster, GameField& field, ISkillParamProvider&) {
	const Position caster_position = field.PositionOf(caster);

	std::vector<Robot*> targets;
	for (int row = 0; row < field.Height(); ++row) {
		for (int column = 0; column < field.Width(); ++column) {
			Position position(row, column);
			if (position == caster_position || caster_position.DistanceTo(position) > Range()) {
				continue;
			}
			Robot* neighbor = field.OccupantAt(position);
			if (neighbor != nullptr && neighbor->IsAlive()) {
				targets.push_back(neighbor);
			}
		}
	}
	if (targets.empty() || !caster.TrySpendEnergy(kEnergyCost)) {
		return false;
	}
	for (Robot* target : targets) {
		caster.Attack(*target);
		if (target->IsAlive()) {
			target->AddStatus(StatusKind::kOverload);
		}
	}
	return true;
}

int SkillHitAround::Range() const { return 1 + upgrade_level_; }

void SkillHitAround::UpgradeSkill() {
	if (CanUpgrade()) ++upgrade_level_;
}

bool SkillHitAround::CanUpgrade() const {
	return Range() < GameField::kMaxSize - 1;
}

int SkillHitAround::UpgradeLevel() const { return upgrade_level_; }
