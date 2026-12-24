#include "computer_controller.h"

#include <cstdlib>
#include <stdexcept>

ComputerController::ComputerController(Level& level, MovementSystem& movement_system, Logger& logger)
	: level_(level), movement_system_(movement_system), path_finder_(level.GetGameField()),
	logger_(logger) {}

void ComputerController::TakeTurn(Robot& robot) {
	const int old_rank = robot.Rank();
	const std::string robot_name = robot.IsHostileTo(level_.Player()) ? "Enemy robot" : "Friendly robot";
	const Position start = level_.GetGameField().PositionOf(robot);
	const std::string actor = robot_name + " at " + start.ToString();
	const std::optional<Route> route = FindRouteToTarget(robot);
	if (route) {
		Position destination = start.Shifted(route->FirstStep());
		Robot* target = level_.GetGameField().OccupantAt(destination);
		MoveResult result = movement_system_.TryMove(robot, route->FirstStep());
		if (result == MoveResult::kMoved) {
			logger_.LogGameInfo(actor + " moved to " + destination.ToString() + ".");
		} else if (result == MoveResult::kInteracted) {
			std::string action = robot.IsHostileTo(*target) ? " attacked " : " healed ";
			logger_.LogGameInfo(actor + action + "robot at " + destination.ToString() +
				". Target HP: " + std::to_string(target->Health()) + ".");
		} else {
			logger_.LogGameError(actor + " could not move to " + destination.ToString() + ".");
		}
	} else {
		logger_.LogGameInfo(actor + " waited.");
	}

	active_robot_ = &robot;
	for (int index = 0; index < robot.SkillCount(); ++index) {
		const ISkill& skill = robot.SkillAt(index);
		if (!level_.IsPlayerAlive()) break;
		const Position skill_start = level_.GetGameField().PositionOf(robot);
		const int old_health = robot.Health();
		const std::string skill_actor = robot_name + " at " + skill_start.ToString();
		if (robot.UseSkill(skill.Kind(), level_.GetGameField(), *this)) {
			std::string message = skill_actor + " used skill: " + skill.Name();
			if (skill.Kind() == SkillKind::kTeleport) {
				message += " and moved to " + level_.GetGameField().PositionOf(robot).ToString();
			} else if (skill.Kind() == SkillKind::kHeal) {
				message += ". HP: " + std::to_string(old_health) + " -> " + std::to_string(robot.Health());
			}
			logger_.LogGameInfo(message + ".");
		} else {
			logger_.LogGameError(skill_actor + " could not use skill: " + skill.Name() + ".");
		}
		level_.ClearDeadFromField();
	}
	active_robot_ = nullptr;
	if (robot.Rank() > old_rank) {
		logger_.LogGameInfo(robot_name + " at " + level_.GetGameField().PositionOf(robot).ToString() +
			" reached rank " + std::to_string(robot.Rank()) + ".");
	}
}

Position ComputerController::RequestTarget(const ISkill& skill) {
	if (!active_robot_) throw std::logic_error("No active computer robot");
	const Position current = level_.GetGameField().PositionOf(*active_robot_);
	const int radius = skill.Range();
	std::vector<Position> targets;
	const GameField& field = level_.GetGameField();
	for (int row_offset = -radius; row_offset <= radius; ++row_offset) {
		for (int column_offset = -radius; column_offset <= radius; ++column_offset) {
			Position target(current.Row() + row_offset, current.Column() + column_offset);
			if (field.IsPassable(target) && !field.IsOccupied(target)) {
				targets.push_back(target);
			}
		}
	}
	if (targets.empty()) return current;
	return targets[std::rand() % targets.size()];
}

std::optional<Route> ComputerController::FindRouteToTarget(const Robot& robot) const {
	if (robot.IsHostileTo(level_.Player())) {
		return FindRouteTo(robot, level_.Player());
	}
	std::optional<Route> route_to_player;
	if (level_.Player().NeedsHealing()) {
		route_to_player = FindRouteTo(robot, level_.Player());
	}
	return ChooseShorter(route_to_player, FindRouteToNearestHostile(robot));
}

std::optional<Route> ComputerController::FindRouteToNearestHostile(const Robot& robot) const {
	std::optional<Route> nearest_route;
	for (const Robot* candidate : level_.AliveRobots()) {
		if (robot.IsHostileTo(*candidate)) {
			nearest_route = ChooseShorter(nearest_route, FindRouteTo(robot, *candidate));
		}
	}
	return nearest_route;
}

std::optional<Route> ComputerController::FindRouteTo(const Robot& robot,
	const Robot& target) const {
	const GameField& game_field = level_.GetGameField();
	return path_finder_.FindRoute(game_field.PositionOf(robot), game_field.PositionOf(target));
}

std::optional<Route> ComputerController::ChooseShorter(const std::optional<Route>& first,
	const std::optional<Route>& second) const {
	if (!second.has_value()) {
		return first;
	}
	if (!first.has_value() || second->Length() < first->Length()) {
		return second;
	}
	return first;
}
