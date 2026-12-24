#include "item_factory.h"

#include <stdexcept>

#include "item_attack.h"
#include "item_energy.h"
#include "item_heal.h"

IItem* ItemFactory::Create(ItemKind kind) const {
	switch (kind) {
		case ItemKind::kHeal: return new ItemHeal();
		case ItemKind::kEnergy: return new ItemEnergy();
		case ItemKind::kAttack: return new ItemAttack();
	}
	throw std::invalid_argument("Unknown item");
}
