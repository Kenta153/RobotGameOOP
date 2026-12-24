#include "movement_system.h"

MovementSystem::MovementSystem(GameField& game_field) : game_field_(game_field) {}

MoveResult MovementSystem::TryMove(Robot& robot, Direction direction) {
	if (!robot.IsAlive()) return MoveResult::kBlocked;
	if (!robot.CanMove()) {
		return MoveResult::kSlowed;
	}

	const Position destination = game_field_.PositionOf(robot).Shifted(direction);
	if (!game_field_.IsInside(destination)) {
		return MoveResult::kOutside;
	}
	if (!game_field_.IsPassable(destination)) {
		return MoveResult::kBlocked;
	}
	Robot* occupant = game_field_.OccupantAt(destination);
	if (occupant != nullptr) {
		return InteractWith(robot, *occupant);
	}
	return MoveTo(robot, destination);
}

MoveResult MovementSystem::MoveTo(Robot& robot, const Position& destination) {
	if (!robot.TrySpendEnergy(kMoveEnergyCost)) {
		return MoveResult::kNotEnoughEnergy;
	}
	if (!game_field_.MoveRobot(robot, destination)) {
		robot.RestoreEnergy(kMoveEnergyCost);
		return MoveResult::kBlocked;
	}
	return MoveResult::kMoved;
}

MoveResult MovementSystem::InteractWith(Robot& robot, Robot& target) {
	if (!robot.CanInteractWith(target)) {
		return MoveResult::kBlocked;
	}
	if (!robot.TrySpendEnergy(kInteractionEnergyCost)) {
		return MoveResult::kNotEnoughEnergy;
	}
	robot.Interact(target);
	if (!target.IsAlive()) {
		game_field_.RemoveRobot(target);
	}
	return MoveResult::kInteracted;
}
