#ifndef ROBOT_GAME_INVENTORY_H_
#define ROBOT_GAME_INVENTORY_H_

#include <vector>

#include "items/iitem.h"

class Robot;

class Inventory {
public:
	Inventory() = default;
	~Inventory();
	Inventory(const Inventory&) = delete;
	Inventory& operator=(const Inventory&) = delete;
	Inventory(Inventory&&) = delete;
	Inventory& operator=(Inventory&&) = delete;

	void Add(ItemKind kind);
	int Size() const;
	const IItem& At(int index) const;
	void UseItem(int index, Robot& owner);

private:
	std::vector<IItem*> items_;
};

#endif  // ROBOT_GAME_INVENTORY_H_
