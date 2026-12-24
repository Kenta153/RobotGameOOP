#ifndef ROBOT_GAME_ITEMS_ITEM_ATTACK_H_
#define ROBOT_GAME_ITEMS_ITEM_ATTACK_H_

#include "iitem.h"

class ItemAttack : public IItem {
public:
	ItemKind Kind() const override { return ItemKind::kAttack; }
	const char* Name() const override;
	void OnUse(Robot* owner) override;

private:
	static const int kAttackBonus = 5;
	static const int kAttackTurns = 3;
};

#endif  // ROBOT_GAME_ITEMS_ITEM_ATTACK_H_
