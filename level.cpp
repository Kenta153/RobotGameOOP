#include "level.h"

#include <algorithm>
#include <stdexcept>

Level::Level(int width, int height, Robot& player, const Position& player_position)
	: game_field_(width, height) {
	if (player.GetTeam() != Team::kPlayer || !player.GetInventory()) {
		throw std::invalid_argument("Invalid player robot");
	}
	PlaceAndStore(&player, player_position);
}

Level::~Level() {
	for (int index = 1; index < RobotCount(); ++index) delete robots_[index];
}

void Level::PlaceAndStore(Robot* robot, const Position& position) {
	if (!robot || !robot->IsAlive()) throw std::invalid_argument("Invalid robot");
	robots_.push_back(robot);
	if (!game_field_.PlaceRobot(*robot, position)) {
		robots_.pop_back();
		throw std::invalid_argument("The robot cannot be placed in this cell");
	}
}

void Level::AddRobot(Robot* robot, const Position& position) {
	if (std::find(robots_.begin(), robots_.end(), robot) != robots_.end()) {
		throw std::invalid_argument("Robot is already in the level");
	}
	try {
		if (robot && robot->GetInventory()) throw std::invalid_argument("Only player has inventory");
		PlaceAndStore(robot, position);
	} catch (...) {
		delete robot;
		throw;
	}
}

GameField& Level::GetGameField() { return game_field_; }

const GameField& Level::GetGameField() const { return game_field_; }

Robot& Level::Player() { return *robots_.front(); }

const Robot& Level::Player() const { return *robots_.front(); }

std::vector<Robot*> Level::AliveRobots() {
	std::vector<Robot*> alive_robots;
	for (const auto& robot : robots_) {
		if (robot->IsAlive()) {
			alive_robots.push_back(robot);
		}
	}
	return alive_robots;
}

int Level::RobotCount() const { return static_cast<int>(robots_.size()); }

const Robot& Level::RobotAt(int index) const { return *robots_.at(index); }

int Level::CountAliveEnemies() const {
	int count = 0;
	for (const auto& robot : robots_) {
		if (robot->IsAlive() && robot->IsHostileTo(Player())) {
			++count;
		}
	}
	return count;
}

bool Level::IsPlayerAlive() const { return Player().IsAlive(); }

bool Level::IsCompleted() const { return CountAliveEnemies() == 0; }

void Level::RemoveDeadRobots() {
	for (auto it = robots_.begin() + 1; it != robots_.end();) {
		if (!(*it)->IsAlive()) {
			game_field_.RemoveRobot(**it);
			delete *it;
			it = robots_.erase(it);
		} else {
			++it;
		}
	}
}

void Level::ClearDeadFromField() {
	for (const auto& robot : robots_) {
		if (!robot->IsAlive()) {
			game_field_.RemoveRobot(*robot);
		}
	}
}

bool Level::SkillUsedThisTurn() const { return skill_used_this_turn_; }

void Level::SetSkillUsedThisTurn(bool used) { skill_used_this_turn_ = used; }
