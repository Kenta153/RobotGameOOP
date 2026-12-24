#ifndef ROBOT_GAME_STATUS_STATUS_ITEM_PICKUP_H_
#define ROBOT_GAME_STATUS_STATUS_ITEM_PICKUP_H_

#include "status_base.h"

class StatusItemPickup : public StatusBase {
public:
	explicit StatusItemPickup(int count);
	StatusKind Kind() const override;
	const char* Name() const override;
	void OnStatusGet(Robot* owner) override;
	bool IsExpired() const override;

private:
	static constexpr int kItemTypeCount = 3;

	int count_;
	bool is_done_ = false;
};

#endif  // ROBOT_GAME_STATUS_STATUS_ITEM_PICKUP_H_
