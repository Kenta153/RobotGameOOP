#ifndef ROBOT_GAME_SKILLS_SKILL_HIT_AROUND_H_
#define ROBOT_GAME_SKILLS_SKILL_HIT_AROUND_H_

#include "iskill.h"

class SkillHitAround : public ISkill {
public:
	static constexpr const char* kName = "Hit around";
	SkillKind Kind() const override;
	bool ApplySkill(Robot& caster, GameField& field, ISkillParamProvider& provider) override;
	void UpgradeSkill() override;
	bool CanUpgrade() const override;
	int UpgradeLevel() const override;
	int Range() const override;
	const char* Name() const override;

private:
	static const int kEnergyCost = 2;
	int upgrade_level_ = 0;
};

#endif  // ROBOT_GAME_SKILLS_SKILL_HIT_AROUND_H_
