#include "skill_factory.h"

#include <stdexcept>

#include "skill_far_hit.h"
#include "skill_heal.h"
#include "skill_hit_around.h"
#include "skill_teleport.h"

ISkill* SkillFactory::Create(SkillKind kind, int upgrade_level) const {
	if (upgrade_level < 0) throw std::invalid_argument("Invalid skill level");
	ISkill* skill = CreateBasic(kind);
	for (int upgrade = 0; upgrade < upgrade_level; ++upgrade) {
		if (!skill->CanUpgrade()) {
			delete skill;
			throw std::invalid_argument("Invalid skill upgrades");
		}
		skill->UpgradeSkill();
	}
	return skill;
}

ISkill* SkillFactory::CreateBasic(SkillKind kind) const {
	switch (kind) {
		case SkillKind::kHitAround:
			return new SkillHitAround();
		case SkillKind::kFarHit:
			return new SkillFarHit();
		case SkillKind::kHeal:
			return new SkillHeal();
		case SkillKind::kTeleport:
			return new SkillTeleport();
	}
	throw std::invalid_argument("Unknown skill kind");
}

const char* SkillFactory::NameOf(SkillKind kind) const {
	switch (kind) {
		case SkillKind::kHitAround:
			return SkillHitAround::kName;
		case SkillKind::kFarHit:
			return SkillFarHit::kName;
		case SkillKind::kHeal:
			return SkillHeal::kName;
		case SkillKind::kTeleport:
			return SkillTeleport::kName;
	}
	throw std::invalid_argument("Unknown skill kind");
}
