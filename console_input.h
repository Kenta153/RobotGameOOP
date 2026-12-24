#ifndef ROBOT_GAME_CONSOLE_INPUT_H_
#define ROBOT_GAME_CONSOLE_INPUT_H_

#include <istream>
#include <optional>

#include "config/key_config.h"
#include "logging/log_config.h"
#include "player_command.h"
#include "position.h"

class ConsoleInput {
public:
	explicit ConsoleInput(std::istream& input,
		const KeyConfig& key_config = KeyConfig());

	std::optional<int> ReadChoice(int option_count);
	std::optional<Position> ReadTarget();
	std::optional<PlayerCommand> ReadCommand();
	LogConfig ReadLogConfig();
	const KeyConfig& GetKeyConfig() const;

private:
	std::istream& input_;
	KeyConfig key_config_;
};

#endif  // ROBOT_GAME_CONSOLE_INPUT_H_
