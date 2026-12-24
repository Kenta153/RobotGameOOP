#ifndef ROBOT_GAME_LEVELS_RANDOM_LEVEL_GENERATOR_H_
#define ROBOT_GAME_LEVELS_RANDOM_LEVEL_GENERATOR_H_

#include <limits>
#include <stdexcept>

#include "../game_modifiers.h"
#include "../level.h"
#include "../level_factory.h"

template <int MaxLevels = 0>
class RandomLevelGenerator {
public:
	static_assert(MaxLevels >= 0, "MaxLevels cannot be negative");

	const char* Mode() const { return MaxLevels == 0 ? "endless" : "random"; }
	void Reset() { current_level_ = 0; }

	bool HasNextLevel() const { return MaxLevels == 0 || current_level_ < MaxLevels; }

	int CurrentLevelNumber() const { return current_level_; }

	void SetCurrentLevelNumber(int level_number) {
		if (level_number < 1 || (MaxLevels != 0 && level_number > MaxLevels)) {
			throw std::out_of_range("Saved level number is out of range");
		}
		current_level_ = level_number;
	}

	Level* CreateNextLevel(const GameModifiers& modifiers, Robot& player) {
		if (!HasNextLevel()) {
			throw std::logic_error("All random levels have been generated");
		}
		if (current_level_ == std::numeric_limits<int>::max()) {
			throw std::overflow_error("Level number overflow");
		}
		Level* level = factory_.CreateRandom(current_level_ + 1, modifiers, player);
		++current_level_;
		return level;
	}

private:
	int current_level_ = 0;
	LevelFactory factory_;
};

#endif  // ROBOT_GAME_LEVELS_RANDOM_LEVEL_GENERATOR_H_
