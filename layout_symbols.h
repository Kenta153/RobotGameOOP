#ifndef ROBOT_GAME_LAYOUT_SYMBOLS_H_
#define ROBOT_GAME_LAYOUT_SYMBOLS_H_

class LayoutSymbols {
public:
	static const char kWall = '+';
	static const char kFloor = '.';
	static const char kPlayer = 'P';
	static const char kEnemy = 'E';
	static const char kFriend = 'F';

	LayoutSymbols() = delete;
};

#endif  // ROBOT_GAME_LAYOUT_SYMBOLS_H_
