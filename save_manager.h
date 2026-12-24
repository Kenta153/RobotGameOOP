#ifndef ROBOT_GAME_SAVE_MANAGER_H_
#define ROBOT_GAME_SAVE_MANAGER_H_

#include <string>

#include "game_modifiers.h"
#include "json.hpp"
#include "level.h"

class SaveManager {
public:
	void Save(const Level& level, const GameModifiers& modifiers, int level_number,
		const std::string& mode) const;
	Level* Load(GameModifiers& modifiers, int& level_number, std::string& mode, Robot*& player) const;

private:
	int ReadInt(const nlohmann::json& value) const;
	const nlohmann::json& ReadArray(const nlohmann::json& object, const char* key) const;
	void LoadStatus(Robot& robot, const nlohmann::json& data) const;
	nlohmann::json SaveField(const GameField& field) const;
	void LoadField(const nlohmann::json& data, GameField& field) const;
	nlohmann::json SaveRobot(const Robot& robot, const Position& position, bool is_player) const;
	Robot* LoadRobot(const nlohmann::json& data, bool is_player) const;
	nlohmann::json SaveModifiers(const GameModifiers& modifiers) const;
	GameModifiers LoadModifiers(const nlohmann::json& data, int version) const;

	static constexpr const char* kSaveFile = "savegame.json";
	static constexpr int kSaveFormatVersion = 3;
};

#endif
