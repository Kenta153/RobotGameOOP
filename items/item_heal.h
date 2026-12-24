#ifndef ROBOT_GAME_ITEMS_ITEM_HEAL_H_
#define ROBOT_GAME_ITEMS_ITEM_HEAL_H_

#include "iitem.h"

class ItemHeal : public IItem {
public:
	ItemKind Kind() const override { return ItemKind::kHeal; }
	const char* Name() const override;
	void OnUse(Robot* owner) override;

private:
	static const int kHealAmount = 25;
};

#endif  // ROBOT_GAME_ITEMS_ITEM_HEAL_H_
