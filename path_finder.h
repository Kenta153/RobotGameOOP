#ifndef ROBOT_GAME_PATH_FINDER_H_
#define ROBOT_GAME_PATH_FINDER_H_

#include <array>
#include <optional>
#include <vector>

#include "field/game_field.h"
#include "position.h"
#include "route.h"

class PathFinder {
public:
	explicit PathFinder(const GameField& game_field);

	std::optional<Route> FindRoute(const Position& from, const Position& target) const;
	std::vector<bool> ReachableCells(const Position& from) const;

private:
	std::vector<std::optional<Route>> Search(const Position& from,
		const std::optional<Position>& target) const;

	static constexpr std::array<Direction, 4> kAllDirections = {
			Direction::kUp, Direction::kDown, Direction::kLeft, Direction::kRight};
	const GameField& game_field_;
};

#endif
