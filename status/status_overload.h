#ifndef ROBOT_GAME_STATUS_STATUS_OVERLOAD_H_
#define ROBOT_GAME_STATUS_STATUS_OVERLOAD_H_

#include "status_base.h"

class StatusOverload : public StatusBase {
public:
	StatusKind Kind() const override;
	const char* Name() const override;
	bool OnSkillUse(Robot* owner) override;
	bool IsExpired() const override;
	int Amount() const override;

private:
	bool is_used_ = false;
};

#endif  // ROBOT_GAME_STATUS_STATUS_OVERLOAD_H_
