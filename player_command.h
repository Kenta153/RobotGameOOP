#ifndef ROBOT_GAME_PLAYER_COMMAND_H_
#define ROBOT_GAME_PLAYER_COMMAND_H_

enum class PlayerCommand {
	kSwitchView,
	kUseItem,
	kUseSkill,
	kMoveUp,
	kMoveDown,
	kMoveLeft,
	kMoveRight,
	kWait,
	kSave,
	kLoad,
	kQuit
};

#endif  // ROBOT_GAME_PLAYER_COMMAND_H_
