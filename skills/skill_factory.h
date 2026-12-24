#ifndef ROBOT_GAME_SKILLS_SKILL_FACTORY_H_
#define ROBOT_GAME_SKILLS_SKILL_FACTORY_H_

#include <array>

#include "iskill.h"
#include "skill_kind.h"

class SkillFactory {
public:
	static constexpr std::array<SkillKind, 4> kAllKinds = {SkillKind::kHitAround, SkillKind::kFarHit,
			SkillKind::kHeal, SkillKind::kTeleport};

	ISkill* Create(SkillKind kind, int upgrade_level = 0) const;

	const char* NameOf(SkillKind kind) const;

private:
	ISkill* CreateBasic(SkillKind kind) const;
};

#endif  // ROBOT_GAME_SKILLS_SKILL_FACTORY_H_
