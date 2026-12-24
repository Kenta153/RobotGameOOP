#ifndef ROBOT_GAME_CONFIG_KEY_CONFIG_H_
#define ROBOT_GAME_CONFIG_KEY_CONFIG_H_

#include <optional>
#include <string>
#include <map>

#include "../player_command.h"

class KeyConfig {
public:
	KeyConfig();
	explicit KeyConfig(const std::string& file_path);

	std::optional<PlayerCommand> FindCommand(char key) const;
	char KeyFor(PlayerCommand command) const;
	bool IsUsingDefault() const;
	const std::string& WarningMessage() const;

private:
	void SetDefaults();
	bool TryLoadFromFile(const std::string& file_path);
	std::optional<PlayerCommand> ParseCommandName(const std::string& name) const;
	char NormalizeKey(char key) const;

	std::map<char, PlayerCommand> key_to_command_;
	bool using_default_ = true;
	std::string warning_message_;
};

#endif  // ROBOT_GAME_CONFIG_KEY_CONFIG_H_
