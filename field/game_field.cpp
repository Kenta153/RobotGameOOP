#include "game_field.h"
#include "../robot.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

GameField::GameField(int width, int height) : width_(width), height_(height) {
	if (width < kMinSize || width > kMaxSize || height < kMinSize || height > kMaxSize) {
		throw std::invalid_argument("Invalid game field size");
	}
	cells_.assign(CellCount(), Cell(true));
}

int GameField::Width() const { return width_; }

int GameField::Height() const { return height_; }

int GameField::CellCount() const { return width_ * height_; }

int GameField::IndexOf(const Position& position) const {
	if (!IsInside(position)) throw std::out_of_range("Position outside the field");
	return position.Row() * width_ + position.Column();
}

bool GameField::IsInside(const Position& position) const {
	return position.Row() >= 0 && position.Row() < height_ && position.Column() >= 0 &&
		position.Column() < width_;
}

bool GameField::IsPassable(const Position& position) const {
	return IsInside(position) && cells_[IndexOf(position)].IsPassable();
}

bool GameField::IsOccupied(const Position& position) const {
	return IsInside(position) && cells_[IndexOf(position)].IsOccupied();
}

Robot* GameField::OccupantAt(const Position& position) {
	return IsInside(position) ? cells_[IndexOf(position)].Occupant() : nullptr;
}

const Robot* GameField::OccupantAt(const Position& position) const {
	return IsInside(position) ? cells_[IndexOf(position)].Occupant() : nullptr;
}

int GameField::FindRobotIndex(const Robot& robot) const {
	for (int index = 0; index < CellCount(); ++index) {
		if (cells_[index].Occupant() == &robot) return index;
	}
	return -1;
}

Position GameField::PositionOf(const Robot& robot) const {
	int index = FindRobotIndex(robot);
	if (index < 0) throw std::out_of_range("The robot is not on the game field");
	return Position(index / width_, index % width_);
}

bool GameField::SetPassable(const Position& position, bool is_passable) {
	return IsInside(position) && cells_[IndexOf(position)].SetPassable(is_passable);
}

bool GameField::PlaceRobot(Robot& robot, const Position& position) {
	return FindRobotIndex(robot) == -1 && IsInside(position) &&
		cells_[IndexOf(position)].Place(robot);
}

bool GameField::MoveRobot(Robot& robot, const Position& destination) {
	const int current_index = FindRobotIndex(robot);
	if (current_index < 0 || !IsInside(destination) ||
		!cells_[IndexOf(destination)].Place(robot)) {
		return false;
	}
	cells_[current_index].Clear();
	cells_[IndexOf(destination)].ApplyStatuses(robot);
	return true;
}

void GameField::RemoveRobot(const Robot& robot) {
	if (robot.IsAlive()) throw std::invalid_argument("Cannot remove a living robot");
	const int index = FindRobotIndex(robot);
	if (index >= 0) cells_[index].Clear();
}

void GameField::AddCellStatus(const Position& position, StatusKind kind) {
	if (!IsPassable(position)) throw std::invalid_argument("Invalid status cell");
	cells_[IndexOf(position)].AddStatusKind(kind);
}

void GameField::GenerateCellStatuses(int extra_density_percent) {
	const int extra = std::clamp(extra_density_percent, 0, 60);
	const int zero_threshold = kZeroStatusThreshold - extra / 3;
	const int one_threshold = kOneStatusThreshold - extra / 4;
	for (Cell& cell : cells_) {
		if (!cell.IsPassable()) {
			continue;
		}
		const int roll = std::rand() % kPercentScale;
		int count = 0;
		if (roll >= one_threshold) {
			count = kMaxStatusesPerCell;
		} else if (roll >= zero_threshold) {
			count = 1;
		}
		for (int i = 0; i < count; ++i) {
			cell.AddStatusKind(
				static_cast<StatusKind>(std::rand() % kStatusKindCount));
		}
	}
}

bool GameField::HasStatuses(const Position& position) const {
	return IsInside(position) && cells_[IndexOf(position)].HasStatuses();
}

const std::vector<StatusKind>& GameField::CellStatusesAt(
	const Position& position) const {
	if (!IsInside(position)) {
		throw std::out_of_range("Position is outside the game field");
	}
	return cells_[IndexOf(position)].StatusKinds();
}
