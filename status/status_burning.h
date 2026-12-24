#ifndef ROBOT_GAME_STATUS_STATUS_BURNING_H_
#define ROBOT_GAME_STATUS_STATUS_BURNING_H_

#include "status_base.h"

class StatusBurning : public StatusBase {
public:
	explicit StatusBurning(int turns);
	StatusKind Kind() const override;
	const char* Name() const override;
	void OnTurnEnd(Robot* owner) override;
	int Amount() const override;
	void Merge(const IStatus& other) override;
	bool IsExpired() const override;

private:
	static const int kDamagePerTurn = 5;
	int turns_;
};

#endif  // ROBOT_GAME_STATUS_STATUS_BURNING_H_
