#ifndef ROBOT_GAME_LEVELS_FILE_LEVEL_GENERATOR_H_
#define ROBOT_GAME_LEVELS_FILE_LEVEL_GENERATOR_H_

#include <string>
#include <vector>

#include "../game_modifiers.h"
#include "../level.h"
#include "../level_factory.h"

class FileLevelGenerator {
public:
	explicit FileLevelGenerator(const std::vector<std::string>& level_files);

	const char* Mode() const { return "fixed"; }
	void Reset();
	bool HasNextLevel() const;
	int CurrentLevelNumber() const;
	void SetCurrentLevelNumber(int level_number);
	Level* CreateNextLevel(const GameModifiers& modifiers, Robot& player);

private:
	std::vector<std::string> ReadLayoutFromFile(const std::string& path) const;

	std::vector<std::string> level_files_;
	int current_index_ = 0;
	LevelFactory factory_;
};

#endif  // ROBOT_GAME_LEVELS_FILE_LEVEL_GENERATOR_H_
