#ifndef ROBOT_GAME_STATUS_STATUS_SHIELD_H_
#define ROBOT_GAME_STATUS_STATUS_SHIELD_H_

#include "status_base.h"

class StatusShield : public StatusBase {
public:
	explicit StatusShield(int amount);
	StatusKind Kind() const override;
	const char* Name() const override;
	int OnDamageGet(Robot* owner, int damage) override;
	int Amount() const override;
	void Merge(const IStatus& other) override;
	bool IsExpired() const override;

private:
	int amount_;
};

#endif  // ROBOT_GAME_STATUS_STATUS_SHIELD_H_
