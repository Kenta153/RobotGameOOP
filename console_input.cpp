#include "console_input.h"

#include <limits>
#include <sstream>
#include <string>

ConsoleInput::ConsoleInput(std::istream& input, const KeyConfig& key_config)
	: input_(input), key_config_(key_config) {}

std::optional<int> ConsoleInput::ReadChoice(int option_count) {
	std::string token;
	if (!(input_ >> token)) {
		return std::nullopt;
	}
	std::istringstream parser(token);
	int choice;
	char extra;
	if (parser >> choice && !(parser >> extra) && choice >= 1 && choice <= option_count) {
		return choice - 1;
	}
	return -1;
}

std::optional<PlayerCommand> ConsoleInput::ReadCommand() {
	std::string token;
	if (!(input_ >> token)) {
		return PlayerCommand::kQuit;
	}
	if (token.size() == 1) {
		return key_config_.FindCommand(token[0]);
	}
	return std::nullopt;
}

std::optional<Position> ConsoleInput::ReadTarget() {
	int row = 0;
	int column = 0;
	if (!(input_ >> row >> column)) {
		input_.clear();
		input_.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return std::nullopt;
	}
	return Position(row, column);
}

LogConfig ConsoleInput::ReadLogConfig() {
	std::string line;
	LogConfig config;
	if (!std::getline(input_ >> std::ws, line)) {
		return config;
	}
	for (char ch : line) {
		if (ch == '1') {
			config.app_info = true;
		} else if (ch == '2') {
			config.game_info = true;
		} else if (ch == '3') {
			config.app_error = true;
		} else if (ch == '4') {
			config.game_error = true;
		} else if (ch == '5') {
			config.app_info = true;
			config.game_info = true;
			config.app_error = true;
			config.game_error = true;
		}
	}
	return config;
}

const KeyConfig& ConsoleInput::GetKeyConfig() const { return key_config_; }
