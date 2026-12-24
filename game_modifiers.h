#ifndef ROBOT_GAME_GAME_MODIFIERS_H_
#define ROBOT_GAME_GAME_MODIFIERS_H_

#include "difficulty.h"

class GameModifiers {
public:
	explicit GameModifiers(Difficulty difficulty = Difficulty::kEasy);
	GameModifiers(Difficulty difficulty, bool one_skill_per_turn, bool random_status_each_turn,
		bool keep_statuses_on_next_level, bool forbid_skill_upgrades);

	Difficulty GetDifficulty() const;
	int EnemyRankBonus() const;
	bool OneSkillPerTurn() const;
	bool RandomStatusEachTurn() const;
	bool KeepStatusesOnNextLevel() const;
	bool ForbidSkillUpgrades() const;

private:
	void ValidateDifficulty() const;
	void ApplyRandomModifiers();

	Difficulty difficulty_;
	bool one_skill_per_turn_ = false;
	bool random_status_each_turn_ = false;
	bool keep_statuses_on_next_level_ = false;
	bool forbid_skill_upgrades_ = false;
};

#endif
