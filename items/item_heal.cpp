#include "item_heal.h"

#include "../robot.h"

const char* ItemHeal::Name() const { return "Heal potion"; }

void ItemHeal::OnUse(Robot* owner) { owner->Heal(kHealAmount); }
