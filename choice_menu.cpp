#include "choice_menu.h"

#include <stdexcept>

ChoiceMenu::ChoiceMenu(ConsoleInput& input, ConsoleRenderer& renderer)
	: input_(input), renderer_(renderer) {}

std::optional<int> ChoiceMenu::Choose(int options_count) {
	if (options_count <= 0) throw std::invalid_argument("Invalid number of menu options");
	while (true) {
		renderer_.RenderChoicePrompt(options_count);
		const auto choice = input_.ReadChoice(options_count);
		if (!choice || *choice >= 0) return choice;
		renderer_.RenderMessage("Invalid choice, try again.");
	}
}
