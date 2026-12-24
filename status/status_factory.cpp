#include "status_factory.h"

#include <cstdlib>
#include <stdexcept>

#include "status_attack_boost.h"
#include "status_burning.h"
#include "status_item_pickup.h"
#include "status_overload.h"
#include "status_shield.h"
#include "status_slow.h"
#include "../robot.h"

IStatus* StatusFactory::Create(StatusKind kind, int amount, int bonus) const {
	switch (kind) {
		case StatusKind::kSlow: return new StatusSlow(amount);
		case StatusKind::kBurning: return new StatusBurning(amount);
		case StatusKind::kShield: return new StatusShield(amount);
		case StatusKind::kOverload:
			if (amount != 1) throw std::invalid_argument("Invalid overload");
			return new StatusOverload();
		case StatusKind::kAttackBoost: return new StatusAttackBoost(bonus, amount);
		case StatusKind::kItemPickup: return new StatusItemPickup(amount);
	}
	throw std::invalid_argument("Unknown status");
}

void StatusFactory::ApplyCellStatus(Robot& robot, StatusKind kind) const {
	switch (kind) {
		case StatusKind::kSlow: robot.AddStatus(kind, 1); return;
		case StatusKind::kBurning: robot.AddStatus(kind, 2); return;
		case StatusKind::kShield: robot.AddStatus(kind, 10); return;
		case StatusKind::kOverload: robot.AddStatus(kind, 1); return;
		case StatusKind::kAttackBoost: robot.AddStatus(kind, 2, 3); return;
		case StatusKind::kItemPickup: robot.AddStatus(kind, 1); return;
	}
	throw std::invalid_argument("Unknown cell status");
}

const char* StatusFactory::ApplyDifficultyStatus(Robot& robot) const {
	switch (std::rand() % 5) {
		case 0: return robot.AddStatus(StatusKind::kSlow, 1);
		case 1: return robot.AddStatus(StatusKind::kBurning, 2);
		case 2: return robot.AddStatus(StatusKind::kOverload, 1);
		case 3: return robot.AddStatus(StatusKind::kShield, 5);
		default: return robot.AddStatus(StatusKind::kAttackBoost, 2, 2);
	}
}
