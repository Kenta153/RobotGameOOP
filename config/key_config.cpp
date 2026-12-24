#include "key_config.h"

#include <algorithm>
#include <cctype>
#include <vector>
#include <fstream>
#include <iterator>

#include "json.hpp"

using json = nlohmann::json;

namespace {
struct CommandBindingSpec {
	PlayerCommand command;
	const char* name;
	char default_key;
};

constexpr CommandBindingSpec kCommandSpecs[] = {
		{PlayerCommand::kMoveUp, "move_up", 'w'},     {PlayerCommand::kMoveDown, "move_down", 's'},
		{PlayerCommand::kMoveLeft, "move_left", 'a'}, {PlayerCommand::kMoveRight, "move_right", 'd'},
		{PlayerCommand::kWait, "wait", 'e'},          {PlayerCommand::kUseSkill, "use_skill", 'r'},
		{PlayerCommand::kUseItem, "use_item", 'i'},   {PlayerCommand::kSwitchView, "switch_view", 'v'},
		{PlayerCommand::kSave, "save", 'k'},          {PlayerCommand::kLoad, "load", 'l'},
		{PlayerCommand::kQuit, "quit", 'q'}};
}  // namespace

KeyConfig::KeyConfig() { SetDefaults(); }

KeyConfig::KeyConfig(const std::string& file_path) {
	if (!TryLoadFromFile(file_path)) {
		SetDefaults();
		using_default_ = true;
	} else {
		using_default_ = false;
	}
}

std::optional<PlayerCommand> KeyConfig::FindCommand(char key) const {
	const char normalized = NormalizeKey(key);
	const auto it = key_to_command_.find(normalized);
	if (it == key_to_command_.end()) {
		return std::nullopt;
	}
	return it->second;
}

char KeyConfig::KeyFor(PlayerCommand command) const {
	for (const auto& binding : key_to_command_) {
		if (command == binding.second) return binding.first;
	}
	return '?';
}

bool KeyConfig::IsUsingDefault() const { return using_default_; }

const std::string& KeyConfig::WarningMessage() const { return warning_message_; }

void KeyConfig::SetDefaults() {
	key_to_command_.clear();

	for (const auto& spec : kCommandSpecs) {
		key_to_command_[spec.default_key] = spec.command;
	}
}

bool KeyConfig::TryLoadFromFile(const std::string& file_path) {
	std::ifstream file(file_path);
	if (!file.is_open()) {
		warning_message_ = "Key config file not found (" + file_path + "). Using default keys.";
		return false;
	}

	json parsed;
	try {
		file >> parsed;
	} catch (const std::exception&) {
		warning_message_ = "Invalid JSON format in key config. Using default keys.";
		return false;
	}

	if (!parsed.is_array() || parsed.size() != std::size(kCommandSpecs)) {
		warning_message_ = "Invalid number of key bindings. Using default keys.";
		return false;
	}
	std::map<char, PlayerCommand> bindings;
	std::vector<PlayerCommand> commands;
	for (const auto& entry : parsed) {
		if (!entry.is_object() || !entry.contains("command") || !entry["command"].is_string() ||
			!entry.contains("key") || !entry["key"].is_string()) {
			warning_message_ = "Invalid key binding. Using default keys.";
			return false;
		}
		auto command = ParseCommandName(entry["command"].get<std::string>());
		const std::string key_str = entry["key"].get<std::string>();
		if (!command || key_str.size() != 1 || !std::isgraph(static_cast<unsigned char>(key_str[0]))) {
			warning_message_ = "Invalid key binding. Using default keys.";
			return false;
		}
		char key = NormalizeKey(key_str[0]);
		if (bindings.count(key) || std::find(commands.begin(), commands.end(), *command) != commands.end()) {
			warning_message_ = "Duplicate command or key. Using default keys.";
			return false;
		}
		bindings[key] = *command;
		commands.push_back(*command);
	}
	key_to_command_ = bindings;
	warning_message_.clear();
	return true;
}

char KeyConfig::NormalizeKey(char key) const {
	unsigned char input_key = static_cast<unsigned char>(key);
	return static_cast<char>(std::tolower(input_key));
}

std::optional<PlayerCommand> KeyConfig::ParseCommandName(const std::string& name) const {
	for (const auto& spec : kCommandSpecs) {
		if (name == spec.name) {
			return spec.command;
		}
	}
	return std::nullopt;
}
