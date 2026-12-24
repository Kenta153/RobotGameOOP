#ifndef ROBOT_GAME_SKILLS_SKILL_HEAL_H_
#define ROBOT_GAME_SKILLS_SKILL_HEAL_H_

#include "iskill.h"

class SkillHeal : public ISkill {
public:
	static constexpr const char* kName = "Heal";
	SkillKind Kind() const override;
	bool ApplySkill(Robot& caster, GameField& field, ISkillParamProvider& provider) override;
	void UpgradeSkill() override;
	bool CanUpgrade() const override;
	int UpgradeLevel() const override;
	int Range() const override;
	const char* Name() const override;

private:
	static const int kEnergyCost = 2;
	static const int kHealUpgrade = 10;
	static const int kInitialHeal = 20;
	int upgrade_level_ = 0;
};

#endif  // ROBOT_GAME_SKILLS_SKILL_HEAL_H_
