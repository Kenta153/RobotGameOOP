#ifndef ROBOT_GAME_ROUTE_H_
#define ROBOT_GAME_ROUTE_H_

#include <stdexcept>
#include "direction.h"

class Route {
public:
	Route(Direction first_step, int length) : first_step_(first_step), length_(length) {
		if (length <= 0) throw std::invalid_argument("Invalid route length");
	}

	Direction FirstStep() const { return first_step_; }
	int Length() const { return length_; }

private:
	Direction first_step_;
	int length_;
};

#endif
