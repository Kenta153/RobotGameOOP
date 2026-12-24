#ifndef ROBOT_GAME_STATUS_ISTATUS_H_
#define ROBOT_GAME_STATUS_ISTATUS_H_

#include "status_kind.h"

class Robot;

class IStatus {
public:
	virtual ~IStatus() = default;
	virtual StatusKind Kind() const = 0;
	virtual const char* Name() const = 0;
	virtual bool OnSkillUse(Robot* owner) = 0;
	virtual bool CanMove() const = 0;
	virtual void OnTurnEnd(Robot* owner) = 0;
	virtual int OnDamageGet(Robot* owner, int damage) = 0;
	virtual void OnStatusGet(Robot* owner) = 0;
	virtual int Amount() const = 0;
	virtual int AttackBonus() const = 0;
	virtual void Merge(const IStatus& other) = 0;
	virtual bool IsExpired() const = 0;
};

#endif  // ROBOT_GAME_STATUS_ISTATUS_H_
