#ifndef ROBOT_GAME_GAME_LOOP_H_
#define ROBOT_GAME_GAME_LOOP_H_

#include "computer_controller.h"
#include "game_modifiers.h"
#include "game_result.h"
#include "player_controller.h"

class GameLoop {
public:
	GameLoop(Level& level, ConsoleInput& input, ConsoleRenderer& renderer,
		Logger& logger, const GameModifiers& modifiers);

	GameResult PlayTurn();

private:
	void ApplyRandomStatusToPlayer(Robot& player);

	Level& level_;
	MovementSystem movement_system_;
	PlayerController player_controller_;
	ComputerController computer_controller_;
	Logger& logger_;
	const GameModifiers& modifiers_;
};

#endif
