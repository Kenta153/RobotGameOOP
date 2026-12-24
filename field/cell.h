#ifndef ROBOT_GAME_FIELD_CELL_H_
#define ROBOT_GAME_FIELD_CELL_H_

#include <vector>

#include "../status/status_kind.h"

class Robot;

class Cell {
public:
	static constexpr int kMaxStatuses = 2;

	explicit Cell(bool is_passable);

	bool IsPassable() const;
	bool IsOccupied() const;
	Robot* Occupant();
	const Robot* Occupant() const;

	bool SetPassable(bool is_passable);
	bool Place(Robot& robot);
	void Clear();

	void AddStatusKind(StatusKind kind);
	void ApplyStatuses(Robot& robot);
	bool HasStatuses() const;
	const std::vector<StatusKind>& StatusKinds() const;

private:
	bool is_passable_;
	Robot* occupant_;
	std::vector<StatusKind> statuses_;
};

#endif  // ROBOT_GAME_FIELD_CELL_H_
