#include "game_modifiers.h"

#include <cstdlib>
#include <stdexcept>
#include <vector>

GameModifiers::GameModifiers(Difficulty difficulty) : difficulty_(difficulty) {
	ValidateDifficulty();
	ApplyRandomModifiers();
}

GameModifiers::GameModifiers(Difficulty difficulty, bool one_skill_per_turn,
	bool random_status_each_turn, bool keep_statuses_on_next_level,
	bool forbid_skill_upgrades)
	: difficulty_(difficulty),
	one_skill_per_turn_(one_skill_per_turn),
	random_status_each_turn_(random_status_each_turn),
	keep_statuses_on_next_level_(keep_statuses_on_next_level),
	forbid_skill_upgrades_(forbid_skill_upgrades) {
	ValidateDifficulty();
	int modifiers_count = one_skill_per_turn_ + random_status_each_turn_ +
		keep_statuses_on_next_level_ + forbid_skill_upgrades_;
	if (modifiers_count != static_cast<int>(difficulty_)) {
		throw std::invalid_argument("Invalid number of difficulty modifiers");
	}
}

void GameModifiers::ValidateDifficulty() const {
	if (difficulty_ != Difficulty::kEasy && difficulty_ != Difficulty::kNormal &&
		difficulty_ != Difficulty::kHard) {
		throw std::invalid_argument("Invalid difficulty");
	}
}

void GameModifiers::ApplyRandomModifiers() {
	std::vector<int> available_modifiers = {0, 1, 2, 3};
	for (int count = 0; count < static_cast<int>(difficulty_); ++count) {
		int selected = std::rand() % available_modifiers.size();
		switch (available_modifiers[selected]) {
			case 0: one_skill_per_turn_ = true; break;
			case 1: random_status_each_turn_ = true; break;
			case 2: keep_statuses_on_next_level_ = true; break;
			case 3: forbid_skill_upgrades_ = true; break;
		}
		available_modifiers.erase(available_modifiers.begin() + selected);
	}
}

Difficulty GameModifiers::GetDifficulty() const { return difficulty_; }
int GameModifiers::EnemyRankBonus() const { return static_cast<int>(difficulty_); }
bool GameModifiers::OneSkillPerTurn() const { return one_skill_per_turn_; }
bool GameModifiers::RandomStatusEachTurn() const { return random_status_each_turn_; }
bool GameModifiers::KeepStatusesOnNextLevel() const { return keep_statuses_on_next_level_; }
bool GameModifiers::ForbidSkillUpgrades() const { return forbid_skill_upgrades_; }
