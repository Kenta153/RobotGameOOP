#ifndef ROBOT_GAME_STATUS_FACTORY_H_
#define ROBOT_GAME_STATUS_FACTORY_H_

#include "istatus.h"

class StatusFactory {
public:
	IStatus* Create(StatusKind kind, int amount, int bonus = 0) const;
	void ApplyCellStatus(Robot& robot, StatusKind kind) const;
	const char* ApplyDifficultyStatus(Robot& robot) const;
};

#endif
