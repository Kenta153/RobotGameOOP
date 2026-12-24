#include "inventory.h"

#include <stdexcept>

#include "robot.h"
#include "items/item_factory.h"

Inventory::~Inventory() {
	for (IItem* item : items_) {
		delete item;
	}
}

void Inventory::Add(ItemKind kind) {
	ItemFactory factory;
	IItem* item = factory.Create(kind);
	try {
		items_.push_back(item);
	} catch (...) {
		delete item;
		throw;
	}
}

int Inventory::Size() const { return static_cast<int>(items_.size()); }

const IItem& Inventory::At(int index) const {
	if (index < 0 || index >= Size()) {
		throw std::out_of_range("Item index is out of range");
	}
	return *items_[index];
}

void Inventory::UseItem(int index, Robot& owner) {
	if (owner.GetInventory() != this) {
		throw std::invalid_argument("Inventory belongs to a different robot");
	}
	if (index < 0 || index >= Size()) {
		throw std::out_of_range("Item index is out of range");
	}
	IItem* item = items_[index];
	items_.erase(items_.begin() + index);
	try {
		item->OnUse(&owner);
	} catch (...) {
		delete item;
		throw;
	}
	delete item;
}
