#ifndef ROBOT_GAME_ITEMS_ITEM_ENERGY_H_
#define ROBOT_GAME_ITEMS_ITEM_ENERGY_H_

#include "iitem.h"

class ItemEnergy : public IItem {
public:
	ItemKind Kind() const override { return ItemKind::kEnergy; }
	const char* Name() const override;
	void OnUse(Robot* owner) override;

private:
	static const int kEnergyAmount = 10;
};

#endif  // ROBOT_GAME_ITEMS_ITEM_ENERGY_H_
