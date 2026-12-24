#include "item_energy.h"

#include "../robot.h"

const char* ItemEnergy::Name() const { return "Energy cell"; }

void ItemEnergy::OnUse(Robot* owner) { owner->RestoreEnergy(kEnergyAmount); }
