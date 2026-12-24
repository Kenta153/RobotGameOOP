#ifndef ROBOT_GAME_GAME_H_
#define ROBOT_GAME_GAME_H_

#include <optional>
#include <string>

#include "choice_menu.h"
#include "console_input.h"
#include "game_loop.h"
#include "game_modifiers.h"
#include "game_result.h"
#include "level.h"
#include "level_factory.h"
#include "save_manager.h"
#include "skills/skill_factory.h"

template <typename LevelGenerator, typename Renderer, typename Logger>
class Game {
public:
	Game(LevelGenerator& generator, ConsoleInput& input, Renderer& renderer, Logger& logger,
		SaveManager& save_manager)
		: generator_(generator),
		input_(input),
		renderer_(renderer),
		logger_(logger),
		save_manager_(save_manager) {}

	~Game() { ClearSession(); }
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	void Run() {
		logger_.LogAppInfo("Application started.");
		while (true) {
			const int menu_choice = ShowMainMenu();
			if (menu_choice == kMenuExitOption) {
				logger_.LogAppInfo("Application exited from main menu.");
				break;
			}
			try {
				if (menu_choice == 0) {
					StartNewGame();
				} else if (!TryLoadGame()) {
					continue;
				}
				RunSession();
			} catch (const std::exception& ex) {
				logger_.LogAppError(ex.what());
				renderer_.RenderMessage(ex.what());
			}
			ClearSession();
		}
	}

private:
	static constexpr int kMainMenuOptions = 3;
	static constexpr int kMenuExitOption = 2;
	static constexpr int kDifficultyOptions = 3;

	void ClearSession() {
		delete current_level_;
		delete player_;
		current_level_ = nullptr;
		player_ = nullptr;
	}

	int ShowMainMenu() {
		renderer_.RenderMainMenu();
		ChoiceMenu menu(input_, renderer_);
		return menu.Choose(kMainMenuOptions).value_or(kMenuExitOption);
	}

	void SelectDifficulty() {
		renderer_.RenderDifficultyMenu();
		ChoiceMenu menu(input_, renderer_);
		int choice = menu.Choose(kDifficultyOptions).value_or(0);
		modifiers_ = GameModifiers(static_cast<Difficulty>(choice));
		logger_.LogAppInfo("Difficulty selected: " + std::to_string(choice + 1));
	}

	void StartNewGame() {
		logger_.LogAppInfo("Starting a new game.");
		SelectDifficulty();
		generator_.Reset();
		LevelFactory factory;
		player_ = factory.CreatePlayer();
		current_level_ = generator_.CreateNextLevel(modifiers_, *player_);
		ChooseStartingSkill();
		logger_.LogGameInfo("Level 1 initialized.");
	}

	bool TryLoadGame() {
		logger_.LogAppInfo("Attempting to load saved game.");
		Level* loaded_level = nullptr;
		Robot* loaded_player = nullptr;
		try {
			GameModifiers loaded_modifiers;
			int loaded_number = 0;
			std::string mode;
			loaded_level = save_manager_.Load(loaded_modifiers, loaded_number, mode, loaded_player);
			if (mode != generator_.Mode()) {
				throw std::invalid_argument("Save belongs to the " + mode + " game mode");
			}
			generator_.SetCurrentLevelNumber(loaded_number);
			ClearSession();
			current_level_ = loaded_level;
			player_ = loaded_player;
			loaded_player = nullptr;
			loaded_level = nullptr;
			modifiers_ = loaded_modifiers;
			logger_.LogAppInfo("Saved game loaded successfully.");
			renderer_.RenderMessage("Game loaded successfully.");
			return true;
		} catch (const std::exception& ex) {
			delete loaded_level;
			delete loaded_player;
			logger_.LogAppError(std::string("Failed to load save: ") + ex.what());
			renderer_.RenderMessage(std::string("Load failed: ") + ex.what());
			return false;
		}
	}

	void ChooseStartingSkill() {
		renderer_.RenderStartingSkillMenu();
		ChoiceMenu menu(input_, renderer_);
		const auto choice = menu.Choose(static_cast<int>(SkillFactory::kAllKinds.size()));
		if (!choice) return;
		current_level_->Player().AddSkill(SkillFactory::kAllKinds[*choice]);
	}

	void RunSession() {
		while (current_level_ != nullptr) {
			GameResult result = GameResult::kContinue;
			{
				GameLoop loop(*current_level_, input_, renderer_, logger_, modifiers_);
				do {
					renderer_.Render(*current_level_);
					result = loop.PlayTurn();
					if (result == GameResult::kSaveRequested) {
						SaveGame();
						result = GameResult::kContinue;
					}
				} while (result == GameResult::kContinue);
			}

			if (result == GameResult::kExited) {
				logger_.LogAppInfo("Player exited to main menu.");
				return;
			}
			if (result == GameResult::kLoadRequested) {
				if (!TryLoadGame()) {
					renderer_.RenderMessage("Continuing current game.");
				}
				continue;
			}
			if (result == GameResult::kDefeat) {
				renderer_.Render(*current_level_);
				renderer_.RenderResult(result);
				logger_.LogGameInfo("Game over: Player defeated.");
				return;
			}
			if (result == GameResult::kVictory) {
				logger_.LogGameInfo("Level completed.");
				if (!generator_.HasNextLevel()) {
					renderer_.Render(*current_level_);
					renderer_.RenderResult(result);
					logger_.LogGameInfo("All levels completed. Victory!");
					return;
				}
				Level* next_level = generator_.CreateNextLevel(modifiers_, *player_);
				player_->PrepareForNextLevel(modifiers_.KeepStatusesOnNextLevel());
				delete current_level_;
				current_level_ = next_level;
				logger_.LogGameInfo("Transitioned to level " +
					std::to_string(generator_.CurrentLevelNumber()) + ".");
			}
		}
	}

	void SaveGame() {
		logger_.LogAppInfo("Attempting to save game.");
		try {
			save_manager_.Save(*current_level_, modifiers_, generator_.CurrentLevelNumber(),
				generator_.Mode());
			logger_.LogAppInfo("Game saved successfully.");
			renderer_.RenderMessage("Game saved.");
		} catch (const std::exception& ex) {
			logger_.LogAppError(std::string("Save failed: ") + ex.what());
			renderer_.RenderMessage(std::string("Save failed: ") + ex.what());
		}
	}

	LevelGenerator& generator_;
	ConsoleInput& input_;
	Renderer& renderer_;
	Logger& logger_;
	SaveManager& save_manager_;
	GameModifiers modifiers_;
	Level* current_level_ = nullptr;
	Robot* player_ = nullptr;
};

#endif  // ROBOT_GAME_GAME_H_
