#include "game_loop.h"

#include "status/status_factory.h"

GameLoop::GameLoop(Level& level, ConsoleInput& input, ConsoleRenderer& renderer,
	Logger& logger, const GameModifiers& modifiers)
	: level_(level),
	movement_system_(level.GetGameField()),
	player_controller_(input, movement_system_, level, renderer, logger, modifiers),
	computer_controller_(level, movement_system_, logger),
	logger_(logger),
	modifiers_(modifiers) {}

GameResult GameLoop::PlayTurn() {
	Robot& player = level_.Player();
	if (!player.IsAlive()) return GameResult::kDefeat;
	if (level_.IsCompleted()) return GameResult::kVictory;

	TurnOutcome outcome = player_controller_.TakeTurn(player);
	if (outcome == TurnOutcome::kExitRequested) return GameResult::kExited;
	if (outcome == TurnOutcome::kSaveRequested) return GameResult::kSaveRequested;
	if (outcome == TurnOutcome::kLoadRequested) return GameResult::kLoadRequested;

	player.NotifyTurnEnd();
	level_.ClearDeadFromField();
	if (player.IsAlive() && !level_.IsCompleted()) {
		for (Robot* robot : level_.AliveRobots()) {
			if (robot == &player || !robot->IsAlive()) continue;
			if (!player.IsAlive() || level_.IsCompleted()) break;
			computer_controller_.TakeTurn(*robot);
			robot->NotifyTurnEnd();
			level_.ClearDeadFromField();
		}
	}

	level_.RemoveDeadRobots();
	for (Robot* robot : level_.AliveRobots()) {
		robot->RestoreEnergy(3);
	}
	level_.SetSkillUsedThisTurn(false);

	if (!player.IsAlive()) return GameResult::kDefeat;
	if (level_.IsCompleted()) return GameResult::kVictory;
	if (modifiers_.RandomStatusEachTurn()) {
		ApplyRandomStatusToPlayer(player);
	}
	return GameResult::kContinue;
}

void GameLoop::ApplyRandomStatusToPlayer(Robot& player) {
	StatusFactory factory;
	const char* status_name = factory.ApplyDifficultyStatus(player);
	logger_.LogGameInfo(std::string("Difficulty modifier applied status: ") + status_name);
}
