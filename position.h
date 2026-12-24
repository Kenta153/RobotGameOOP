#ifndef ROBOT_GAME_POSITION_H_
#define ROBOT_GAME_POSITION_H_

#include <string>

#include "direction.h"

class Position {
public:
	Position(int row, int column);

	int Row() const;
	int Column() const;
	std::string ToString() const;
	Position Shifted(Direction direction) const;
	long long DistanceTo(const Position& other) const;
	bool operator==(const Position& other) const;
	bool operator!=(const Position& other) const;

private:
	int row_;
	int column_;
};

#endif  // ROBOT_GAME_POSITION_H_
