#ifndef ROBOT_GAME_STATUS_STATUS_BASE_H_
#define ROBOT_GAME_STATUS_STATUS_BASE_H_

#include "istatus.h"

class StatusBase : public IStatus {
public:
	static constexpr int kMaxAmount = 1000000;

	bool OnSkillUse(Robot* owner) override;
	bool CanMove() const override;
	void OnTurnEnd(Robot* owner) override;
	int OnDamageGet(Robot* owner, int damage) override;
	void OnStatusGet(Robot* owner) override;
	int Amount() const override;
	int AttackBonus() const override;
	void Merge(const IStatus& other) override;
protected:
	void RequirePositive(int amount) const;
	void IncreaseAmount(int& current, int amount) const;
};

#endif  // ROBOT_GAME_STATUS_STATUS_BASE_H_
