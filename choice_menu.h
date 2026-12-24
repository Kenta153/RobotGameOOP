#ifndef ROBOT_GAME_CHOICE_MENU_H_
#define ROBOT_GAME_CHOICE_MENU_H_

#include <optional>

#include "console_input.h"
#include "console_renderer.h"

class ChoiceMenu {
public:
	ChoiceMenu(ConsoleInput& input, ConsoleRenderer& renderer);
	std::optional<int> Choose(int options_count);

private:
	ConsoleInput& input_;
	ConsoleRenderer& renderer_;
};

#endif
