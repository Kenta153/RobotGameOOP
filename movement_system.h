#ifndef ROBOT_GAME_MOVEMENT_SYSTEM_H_
#define ROBOT_GAME_MOVEMENT_SYSTEM_H_

#include "direction.h"
#include "field/game_field.h"
#include "move_result.h"
#include "robot.h"

class MovementSystem {
public:
	explicit MovementSystem(GameField& game_field);

	MoveResult TryMove(Robot& robot, Direction direction);

private:
	static const int kMoveEnergyCost = 1;
	static const int kInteractionEnergyCost = 2;

	MoveResult MoveTo(Robot& robot, const Position& destination);
	MoveResult InteractWith(Robot& robot, Robot& target);

	GameField& game_field_;
};

#endif  // ROBOT_GAME_MOVEMENT_SYSTEM_H_
