#include "cell.h"

#include <cstdlib>
#include <stdexcept>

#include "../robot.h"
#include "../status/status_factory.h"

Cell::Cell(bool is_passable) : is_passable_(is_passable), occupant_(nullptr) {}

bool Cell::IsPassable() const { return is_passable_; }

bool Cell::IsOccupied() const { return occupant_ != nullptr; }

Robot* Cell::Occupant() { return occupant_; }

const Robot* Cell::Occupant() const { return occupant_; }

bool Cell::SetPassable(bool is_passable) {
	if (!is_passable && IsOccupied()) {
		return false;
	}
	is_passable_ = is_passable;
	if (!is_passable_) statuses_.clear();
	return true;
}

bool Cell::Place(Robot& robot) {
	if (!is_passable_ || IsOccupied() || !robot.IsAlive()) {
		return false;
	}
	occupant_ = &robot;
	return true;
}

void Cell::Clear() { occupant_ = nullptr; }

void Cell::AddStatusKind(StatusKind kind) {
	if (!is_passable_ || static_cast<int>(kind) < 0 ||
		static_cast<int>(kind) >= static_cast<int>(StatusKind::kItemPickup) + 1) {
		throw std::invalid_argument("Invalid cell status");
	}
	if (statuses_.size() < kMaxStatuses) {
		statuses_.push_back(kind);
	}
}

bool Cell::HasStatuses() const { return !statuses_.empty(); }

const std::vector<StatusKind>& Cell::StatusKinds() const { return statuses_; }

void Cell::ApplyStatuses(Robot& robot) {
	if (statuses_.empty()) {
		return;
	}
	StatusFactory factory;
	int slow_count = 0;
	for (StatusKind kind : statuses_) {
		if (kind == StatusKind::kSlow) ++slow_count;
	}
	if (slow_count > 0) {
		// Count the current turn once, even if the cell has two slow statuses.
		robot.AddStatus(StatusKind::kSlow, slow_count + 1);
	}
	for (StatusKind kind : statuses_) {
		if (kind != StatusKind::kSlow) factory.ApplyCellStatus(robot, kind);
	}
	statuses_.erase(statuses_.begin() + std::rand() % statuses_.size());
}
