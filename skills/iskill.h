#ifndef ROBOT_GAME_SKILLS_ISKILL_H_
#define ROBOT_GAME_SKILLS_ISKILL_H_

#include "iskill_param_provider.h"
#include "skill_kind.h"

class GameField;
class Robot;

class ISkill {
public:
	virtual ~ISkill() = default;
	virtual SkillKind Kind() const = 0;
	virtual bool ApplySkill(Robot& caster, GameField& field, ISkillParamProvider& provider) = 0;
	virtual void UpgradeSkill() = 0;
	virtual bool CanUpgrade() const = 0;
	virtual int UpgradeLevel() const = 0;
	virtual int Range() const = 0;
	virtual const char* Name() const = 0;
};

#endif  // ROBOT_GAME_SKILLS_ISKILL_H_
