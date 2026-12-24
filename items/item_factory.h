#ifndef ROBOT_GAME_ITEM_FACTORY_H_
#define ROBOT_GAME_ITEM_FACTORY_H_

#include "iitem.h"

class ItemFactory {
public:
	IItem* Create(ItemKind kind) const;
};

#endif
