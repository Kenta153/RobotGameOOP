#ifndef ROBOT_GAME_FIELD_GAME_FIELD_H_
#define ROBOT_GAME_FIELD_GAME_FIELD_H_

#include <vector>

#include "../position.h"
#include "cell.h"

class Robot;

class GameField {
public:
	static constexpr int kMinSize = 5;
	static constexpr int kMaxSize = 40;
	static constexpr int kMaxStatusesPerCell = Cell::kMaxStatuses;
	static constexpr int kPercentScale = 100;
	static constexpr int kZeroStatusThreshold = 60;
	static constexpr int kOneStatusThreshold = 90;
	static constexpr int kStatusKindCount = static_cast<int>(StatusKind::kItemPickup) + 1;

	GameField(int width, int height);
	GameField(const GameField&) = delete;
	GameField& operator=(const GameField&) = delete;

	int Width() const;
	int Height() const;
	int CellCount() const;
	int IndexOf(const Position& position) const;
	bool IsInside(const Position& position) const;
	bool IsPassable(const Position& position) const;
	bool IsOccupied(const Position& position) const;
	Robot* OccupantAt(const Position& position);
	const Robot* OccupantAt(const Position& position) const;
	Position PositionOf(const Robot& robot) const;

	bool SetPassable(const Position& position, bool is_passable);
	bool MoveRobot(Robot& robot, const Position& destination);
	void RemoveRobot(const Robot& robot);
	void AddCellStatus(const Position& position, StatusKind kind);

	void GenerateCellStatuses(int extra_density_percent = 0);

	bool HasStatuses(const Position& position) const;
	const std::vector<StatusKind>& CellStatusesAt(const Position& position) const;

private:
	friend class Level;
	bool PlaceRobot(Robot& robot, const Position& position);
	int width_;
	int height_;
	std::vector<Cell> cells_;
	int FindRobotIndex(const Robot& robot) const;
};

#endif  // ROBOT_GAME_FIELD_GAME_FIELD_H_
