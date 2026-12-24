#ifndef ROBOT_GAME_ITEMS_IITEM_H_
#define ROBOT_GAME_ITEMS_IITEM_H_

#include "item_kind.h"

class Robot;

class IItem {
public:
	virtual ~IItem() = default;
	virtual ItemKind Kind() const = 0;
	virtual const char* Name() const = 0;
	virtual void OnUse(Robot* owner) = 0;
};

#endif  // ROBOT_GAME_ITEMS_IITEM_H_
