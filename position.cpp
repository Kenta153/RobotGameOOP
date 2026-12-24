#include "position.h"

#include <algorithm>
#include <cstdlib>

Position::Position(int row, int column) : row_(row), column_(column) {}

int Position::Row() const { return row_; }

int Position::Column() const { return column_; }

std::string Position::ToString() const {
	return "(" + std::to_string(row_) + ", " + std::to_string(column_) + ")";
}

Position Position::Shifted(Direction direction) const {
	switch (direction) {
		case Direction::kUp:
			return Position(row_ - 1, column_);
		case Direction::kDown:
			return Position(row_ + 1, column_);
		case Direction::kLeft:
			return Position(row_, column_ - 1);
		case Direction::kRight:
			return Position(row_, column_ + 1);
	}
	return *this;
}

bool Position::operator==(const Position& other) const {
	return row_ == other.row_ && column_ == other.column_;
}

bool Position::operator!=(const Position& other) const { return !(*this == other); }

long long Position::DistanceTo(const Position& other) const {
	long long row_distance = row_;
	long long column_distance = column_;
	row_distance -= other.row_;
	column_distance -= other.column_;
	return std::max(std::abs(row_distance), std::abs(column_distance));
}
