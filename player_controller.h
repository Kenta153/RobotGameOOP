#ifndef ROBOT_GAME_PLAYER_CONTROLLER_H_
#define ROBOT_GAME_PLAYER_CONTROLLER_H_

#include <optional>

#include "console_input.h"
#include "console_renderer.h"
#include "game_modifiers.h"
#include "level.h"
#include "logging/logger.h"
#include "movement_system.h"
#include "turn_outcome.h"
#include "skills/iskill_param_provider.h"

class PlayerController : public ISkillParamProvider {
public:
	PlayerController(ConsoleInput& input, MovementSystem& movement_system, Level& level,
		ConsoleRenderer& renderer, Logger& logger, const GameModifiers& modifiers);
	TurnOutcome TakeTurn(Robot& robot);
	Position RequestTarget(const ISkill& skill) override;

private:
	int PromptChoice(int option_count);
	void HandlePendingUpgrades(Robot& robot);
	bool UseSkill(Robot& robot);
	void UseItem(Robot& robot);
	void ChooseUpgrade(Robot& robot);
	std::optional<Direction> ToDirection(PlayerCommand command) const;

	ConsoleInput& input_;
	MovementSystem& movement_system_;
	Level& level_;
	ConsoleRenderer& renderer_;
	Logger& logger_;
	const GameModifiers& modifiers_;
};

#endif
