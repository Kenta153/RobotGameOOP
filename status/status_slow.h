#ifndef ROBOT_GAME_STATUS_STATUS_SLOW_H_
#define ROBOT_GAME_STATUS_STATUS_SLOW_H_

#include "status_base.h"

class StatusSlow : public StatusBase {
public:
	explicit StatusSlow(int turns);
	StatusKind Kind() const override;
	const char* Name() const override;
	bool CanMove() const override;
	void OnTurnEnd(Robot* owner) override;
	int Amount() const override;
	void Merge(const IStatus& other) override;
	bool IsExpired() const override;

private:
	int turns_;
};

#endif  // ROBOT_GAME_STATUS_STATUS_SLOW_H_
