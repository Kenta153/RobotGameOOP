#ifndef ROBOT_GAME_SKILLS_ISKILL_PARAM_PROVIDER_H_
#define ROBOT_GAME_SKILLS_ISKILL_PARAM_PROVIDER_H_

#include "../position.h"

class ISkill;

class ISkillParamProvider {
public:
	virtual ~ISkillParamProvider() = default;
	virtual Position RequestTarget(const ISkill& skill) = 0;
};

#endif  // ROBOT_GAME_SKILLS_ISKILL_PARAM_PROVIDER_H_
