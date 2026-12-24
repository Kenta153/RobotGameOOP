#ifndef ROBOT_GAME_COMPUTER_CONTROLLER_H_
#define ROBOT_GAME_COMPUTER_CONTROLLER_H_

#include <optional>

#include "level.h"
#include "logging/logger.h"
#include "movement_system.h"
#include "path_finder.h"
#include "route.h"
#include "skills/iskill_param_provider.h"

class ComputerController : public ISkillParamProvider {
public:
	ComputerController(Level& level, MovementSystem& movement_system, Logger& logger);

	void TakeTurn(Robot& robot);
	Position RequestTarget(const ISkill& skill) override;

private:
	std::optional<Route> FindRouteToTarget(const Robot& robot) const;
	std::optional<Route> FindRouteToNearestHostile(const Robot& robot) const;
	std::optional<Route> FindRouteTo(const Robot& robot, const Robot& target) const;
	std::optional<Route> ChooseShorter(const std::optional<Route>& first,
		const std::optional<Route>& second) const;

	Level& level_;
	MovementSystem& movement_system_;
	PathFinder path_finder_;
	Logger& logger_;
	const Robot* active_robot_ = nullptr;
};

#endif
