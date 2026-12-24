#ifndef ROBOT_GAME_STATUS_STATUS_ATTACK_BOOST_H_
#define ROBOT_GAME_STATUS_STATUS_ATTACK_BOOST_H_

#include "status_base.h"

class StatusAttackBoost : public StatusBase {
public:
	static constexpr int kMaxBonus = 5;

	StatusAttackBoost(int bonus, int turns);
	StatusKind Kind() const override;
	const char* Name() const override;
	void OnTurnEnd(Robot* owner) override;
	int Amount() const override;
	int AttackBonus() const override;
	void Merge(const IStatus& other) override;
	bool IsExpired() const override;

private:
	int bonus_;
	int turns_;
};

#endif  // ROBOT_GAME_STATUS_STATUS_ATTACK_BOOST_H_
