#ifndef ROBOT_GAME_SKILLS_SKILL_FAR_HIT_H_
#define ROBOT_GAME_SKILLS_SKILL_FAR_HIT_H_

#include "iskill.h"

class SkillFarHit : public ISkill {
public:
	static constexpr const char* kName = "Far hit";
	SkillKind Kind() const override;
	bool ApplySkill(Robot& caster, GameField& field, ISkillParamProvider& provider) override;
	void UpgradeSkill() override;
	bool CanUpgrade() const override;
	int UpgradeLevel() const override;
	int Range() const override;
	const char* Name() const override;

private:
	static const int kBurningTurns = 3;
	static const int kDamageUpgrade = 5;
	static const int kEnergyCost = 2;
	static constexpr int kRange = 3;
	int upgrade_level_ = 0;
};

#endif  // ROBOT_GAME_SKILLS_SKILL_FAR_HIT_H_
