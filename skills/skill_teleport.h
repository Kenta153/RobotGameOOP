#ifndef ROBOT_GAME_SKILLS_SKILL_TELEPORT_H_
#define ROBOT_GAME_SKILLS_SKILL_TELEPORT_H_

#include "iskill.h"

class SkillTeleport : public ISkill {
public:
	static constexpr const char* kName = "Teleport";
	SkillKind Kind() const override;
	bool ApplySkill(Robot& caster, GameField& field, ISkillParamProvider& provider) override;
	void UpgradeSkill() override;
	bool CanUpgrade() const override { return upgrade_level_ == 0; }
	int UpgradeLevel() const override;
	int Range() const override;
	const char* Name() const override;

private:
	static constexpr int kInitialEnergyCost = 2;
	static constexpr int kRange = 5;
	int upgrade_level_ = 0;
};

#endif  // ROBOT_GAME_SKILLS_SKILL_TELEPORT_H_
