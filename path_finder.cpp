#include "path_finder.h"

#include <queue>

PathFinder::PathFinder(const GameField& game_field) : game_field_(game_field) {}

std::optional<Route> PathFinder::FindRoute(const Position& from, const Position& target) const {
	if (!game_field_.IsPassable(from) || !game_field_.IsPassable(target) || from == target) {
		return std::nullopt;
	}
	const auto routes = Search(from, target);
	return routes[game_field_.IndexOf(target)];
}

std::vector<bool> PathFinder::ReachableCells(const Position& from) const {
	std::vector<bool> reachable(game_field_.CellCount(), false);
	if (!game_field_.IsPassable(from)) return reachable;
	const auto routes = Search(from, std::nullopt);
	for (int index = 0; index < game_field_.CellCount(); ++index) {
		reachable[index] = routes[index].has_value();
	}
	reachable[game_field_.IndexOf(from)] = true;
	return reachable;
}

std::vector<std::optional<Route>> PathFinder::Search(
	const Position& from, const std::optional<Position>& target) const {
	std::vector<std::optional<Route>> routes(game_field_.CellCount());
	std::queue<Position> frontier;
	frontier.push(from);
	while (!frontier.empty()) {
		Position current = frontier.front();
		frontier.pop();
		const auto& current_route = routes[game_field_.IndexOf(current)];
		for (Direction direction : kAllDirections) {
			Position next = current.Shifted(direction);
			if (!game_field_.IsPassable(next) || next == from) continue;
			int next_index = game_field_.IndexOf(next);
			if (routes[next_index]) continue;

			bool occupied = game_field_.IsOccupied(next);
			bool is_target = target && next == *target;
			if (occupied && !is_target) continue;

			Direction first_step = direction;
			int length = 1;
			if (current_route) {
				first_step = current_route->FirstStep();
				length = current_route->Length() + 1;
			}
			routes[next_index] = Route(first_step, length);
			if (is_target) return routes;
			frontier.push(next);
		}
	}
	return routes;
}
