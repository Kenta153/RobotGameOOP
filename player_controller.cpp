#include "player_controller.h"

#include <string>
#include <vector>

#include "skills/skill_factory.h"
#include "choice_menu.h"

PlayerController::PlayerController(ConsoleInput& input, MovementSystem& movement_system,
	Level& level, ConsoleRenderer& renderer, Logger& logger,
	const GameModifiers& modifiers)
	: input_(input),
	movement_system_(movement_system),
	level_(level),
	renderer_(renderer),
	logger_(logger),
	modifiers_(modifiers) {}

TurnOutcome PlayerController::TakeTurn(Robot& robot) {
	HandlePendingUpgrades(robot);

	while (true) {
		renderer_.RenderActionPrompt(input_.GetKeyConfig());
		const std::optional<PlayerCommand> command = input_.ReadCommand();
		if (!command.has_value()) {
			renderer_.RenderMessage("Unknown command, try again.");
			continue;
		}
		if (*command == PlayerCommand::kQuit) {
			return TurnOutcome::kExitRequested;
		}
		if (*command == PlayerCommand::kSave) {
			return TurnOutcome::kSaveRequested;
		}
		if (*command == PlayerCommand::kLoad) {
			return TurnOutcome::kLoadRequested;
		}
		if (*command == PlayerCommand::kWait) {
			logger_.LogGameInfo("Player waited.");
			return TurnOutcome::kContinue;
		}
		if (*command == PlayerCommand::kUseSkill) {
			if (modifiers_.OneSkillPerTurn() && level_.SkillUsedThisTurn()) {
				renderer_.RenderMessage(
					"Difficulty modifier: only 1 skill allowed per turn.");
				logger_.LogGameError(
					"Player tried to use more than one skill per turn.");
				continue;
			}
			if (UseSkill(robot)) {
				level_.SetSkillUsedThisTurn(true);
				HandlePendingUpgrades(robot);
			}
			if (level_.IsCompleted()) {
				return TurnOutcome::kContinue;
			}
			renderer_.Render(level_);
			continue;
		}
		if (*command == PlayerCommand::kUseItem) {
			UseItem(robot);
			renderer_.Render(level_);
			continue;
		}
		if (*command == PlayerCommand::kSwitchView) {
			renderer_.SwitchMode();
			renderer_.Render(level_);
			continue;
		}

		const auto direction = ToDirection(*command);
		if (!direction) continue;
		const Position start = level_.GetGameField().PositionOf(robot);
		const Position destination = start.Shifted(*direction);
		Robot* target = level_.GetGameField().OccupantAt(destination);
		const MoveResult result = movement_system_.TryMove(robot, *direction);
		if (result == MoveResult::kMoved) {
			logger_.LogGameInfo("Player moved from " + start.ToString() + " to " + destination.ToString() + ".");
			return TurnOutcome::kContinue;
		}
		if (result == MoveResult::kInteracted) {
			std::string action = robot.IsHostileTo(*target) ? " attacked " : " healed ";
			logger_.LogGameInfo("Player at " + start.ToString() + action + "robot at " +
				destination.ToString() + ". Target HP: " + std::to_string(target->Health()) + ".");
			HandlePendingUpgrades(robot);
			return TurnOutcome::kContinue;
		}
		if (result == MoveResult::kNotEnoughEnergy) {
			renderer_.RenderMessage("Not enough energy.");
			logger_.LogGameError("Player movement failed: not enough energy.");
		} else if (result == MoveResult::kBlocked) {
			renderer_.RenderMessage("Path is blocked.");
			logger_.LogGameError("Player movement failed: path blocked.");
		} else if (result == MoveResult::kOutside) {
			renderer_.RenderMessage("Outside the field.");
			logger_.LogGameError("Player movement failed: outside field.");
		} else {
			renderer_.RenderMessage("Movement is blocked by a status.");
			logger_.LogGameError("Player movement failed: status restriction.");
		}
	}
}

Position PlayerController::RequestTarget(const ISkill& skill) {
	renderer_.RenderSkillRange(level_, skill);
	renderer_.RenderTargetPrompt();
	const std::optional<Position> target = input_.ReadTarget();
	if (target) {
		logger_.LogGameInfo(std::string("Player selected target ") + target->ToString() + " for " + skill.Name() + ".");
		return *target;
	}
	renderer_.RenderMessage("Invalid coordinates.");
	return Position(-1, -1);
}

int PlayerController::PromptChoice(int option_count) {
	ChoiceMenu menu(input_, renderer_);
	return menu.Choose(option_count).value_or(-1);
}

void PlayerController::HandlePendingUpgrades(Robot& robot) {
	if (robot.PendingUpgrades() <= 0) {
		return;
	}
	logger_.LogGameInfo("Player reached rank " +
		std::to_string(robot.Rank()) + ".");
	while (robot.PendingUpgrades() > 0) {
		ChooseUpgrade(robot);
		renderer_.Render(level_);
	}
}

bool PlayerController::UseSkill(Robot& robot) {
	if (robot.SkillCount() == 0) {
		renderer_.RenderMessage("No skills available.");
		return false;
	}
	renderer_.RenderSkillsMenu(robot);
	const int index = PromptChoice(robot.SkillCount());
	if (index < 0) {
		return false;
	}
	const ISkill& chosen_skill = robot.SkillAt(index);
	const Position start = level_.GetGameField().PositionOf(robot);
	const int old_health = robot.Health();
	const bool applied =
		robot.UseSkill(chosen_skill.Kind(), level_.GetGameField(), *this);
	if (applied) {
		renderer_.RenderMessage("Skill applied.");
		std::string message = std::string("Player used skill: ") + chosen_skill.Name() + " at " + start.ToString();
		if (chosen_skill.Kind() == SkillKind::kTeleport) {
			message += " and moved to " + level_.GetGameField().PositionOf(robot).ToString();
		} else if (chosen_skill.Kind() == SkillKind::kHeal) {
			message += ". HP: " + std::to_string(old_health) + " -> " + std::to_string(robot.Health());
		} else if (chosen_skill.Kind() == SkillKind::kHitAround) {
			message += ", radius " + std::to_string(chosen_skill.Range());
		}
		logger_.LogGameInfo(message + ".");
	} else {
		renderer_.RenderMessage("Failed to apply skill.");
		logger_.LogGameError(std::string("Player failed to apply skill: ") +
			chosen_skill.Name() + " at " + start.ToString() + ".");
	}
	level_.ClearDeadFromField();
	return applied;
}

void PlayerController::UseItem(Robot& robot) {
	Inventory* inventory = robot.GetInventory();
	if (inventory == nullptr || inventory->Size() == 0) {
		renderer_.RenderMessage("Inventory is empty.");
		return;
	}
	renderer_.RenderInventoryMenu(*inventory);
	const int index = PromptChoice(inventory->Size());
	if (index >= 0) {
		const std::string item_name = inventory->At(index).Name();
		inventory->UseItem(index, robot);
		logger_.LogGameInfo("Player used item: " + item_name + ".");
	}
}

void PlayerController::ChooseUpgrade(Robot& robot) {
	SkillFactory factory;
	std::vector<std::string> options;
	std::vector<SkillKind> kinds;
	for (SkillKind kind : SkillFactory::kAllKinds) {
		const ISkill* skill = robot.FindSkill(kind);
		const bool has_skill = skill != nullptr;
		if (has_skill && (modifiers_.ForbidSkillUpgrades() || !skill->CanUpgrade())) {
			continue;
		}
		kinds.push_back(kind);
		options.push_back(std::string(has_skill ? "Upgrade " : "Learn ") +
			factory.NameOf(kind));
	}
	if (options.empty()) {
		robot.ClearPendingUpgrades();
		return;
	}
	renderer_.RenderUpgradeMenu(options);
	const int index =
		PromptChoice(static_cast<int>(kinds.size()));
	if (index < 0) {
		robot.ClearPendingUpgrades();
		return;
	}
	const SkillKind chosen = kinds[index];
	if (robot.FindSkill(chosen) != nullptr) {
		robot.SpendUpgradeOnSkill(chosen);
		logger_.LogGameInfo(std::string("Player upgraded skill: ") +
			factory.NameOf(chosen) + ".");
	} else {
		robot.SpendUpgradeToLearn(chosen);
		logger_.LogGameInfo(std::string("Player learned skill: ") +
			factory.NameOf(chosen) + ".");
	}
}

std::optional<Direction> PlayerController::ToDirection(PlayerCommand command) const {
	switch (command) {
		case PlayerCommand::kMoveUp:
			return Direction::kUp;
		case PlayerCommand::kMoveDown:
			return Direction::kDown;
		case PlayerCommand::kMoveLeft:
			return Direction::kLeft;
		case PlayerCommand::kMoveRight:
			return Direction::kRight;
		default:
			return std::nullopt;
	}
}
