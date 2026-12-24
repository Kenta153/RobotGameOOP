#ifndef ROBOT_GAME_MODE_THEME_H_
#define ROBOT_GAME_MODE_THEME_H_

#include "entity_style.h"

struct ModeTheme {
	EntityStyle player;
	EntityStyle enemy;
	EntityStyle friend_robot;
	EntityStyle wall;
	EntityStyle floor;
	EntityStyle status_cell;
};

#endif
