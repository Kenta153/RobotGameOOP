#include "status_item_pickup.h"

#include <cstdlib>

#include "../robot.h"

StatusItemPickup::StatusItemPickup(int count) : count_(count) { RequirePositive(count); }

StatusKind StatusItemPickup::Kind() const { return StatusKind::kItemPickup; }

const char* StatusItemPickup::Name() const { return "Item pickup"; }

void StatusItemPickup::OnStatusGet(Robot* owner) {
	Inventory* inventory = owner->GetInventory();
	if (inventory == nullptr) {
		is_done_ = true;
		return;
	}
	for (int i = 0; i < count_; ++i) {
		inventory->Add(static_cast<ItemKind>(std::rand() % kItemTypeCount));
	}
	is_done_ = true;
}

bool StatusItemPickup::IsExpired() const { return is_done_; }
