#include "game_application.h"

#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>

#include "choice_menu.h"
#include "config/key_config.h"
#include "console_input.h"
#include "console_renderer.h"
#include "custom_file_renderer.h"
#include "game.h"
#include "levels/file_level_generator.h"
#include "levels/random_level_generator.h"
#include "logging/game_logger.h"
#include "logging/log_level.h"
#include "logging/split_file_policy.h"
#include "logging/single_file_policy.h"
#include "save_manager.h"

template <typename Renderer>
void GameApplication::RunGame(ConsoleInput& input, Renderer& renderer) {
	constexpr int kRandomModeLevelCount = 3;
	constexpr int kGameModeOptions = 3;

	renderer.RenderLogMenu();
	const LogConfig log_config = input.ReadLogConfig();

#ifdef ROBOT_GAME_SINGLE_LOG
	using LogPolicy = SingleFilePolicy;
	LogPolicy log_policy("game.log");
#else
	using LogPolicy = SplitFilePolicy;
	LogPolicy log_policy("info.log", "errors.log");
#endif
	using LoggerType = GameLogger<LogPolicy>;
	LoggerType logger(log_policy, log_config);
	SaveManager save_manager;

	renderer.RenderGameModeMenu(kRandomModeLevelCount);
	ChoiceMenu menu(input, renderer);
	const auto selected_mode = menu.Choose(kGameModeOptions);
	if (!selected_mode) return;

	if (*selected_mode == 1) {
		RandomLevelGenerator<kRandomModeLevelCount> generator;
		Game<RandomLevelGenerator<kRandomModeLevelCount>, Renderer, LoggerType>
			game(generator, input, renderer, logger, save_manager);
		game.Run();
	} else if (*selected_mode == 2) {
		RandomLevelGenerator<> generator;
		Game<RandomLevelGenerator<>, Renderer, LoggerType>
			game(generator, input, renderer, logger, save_manager);
		game.Run();
	} else {
		FileLevelGenerator generator(
			{"levels/level1.txt", "levels/level2.txt"});
		Game<FileLevelGenerator, Renderer, LoggerType>
			game(generator, input, renderer, logger, save_manager);
		game.Run();
	}
}

int GameApplication::Run() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	try {
		KeyConfig key_config("config/keys.json");
		ConsoleInput input(std::cin, key_config);
		ConsoleRenderer renderer(std::cout);

		if (key_config.IsUsingDefault()) {
			renderer.RenderMessage(key_config.WarningMessage());
		}

		renderer.RenderVisualizationMenu();
		ChoiceMenu menu(input, renderer);
		const auto selected_renderer = menu.Choose(2);
		if (!selected_renderer) return 0;

		if (*selected_renderer == 0) {
			RunGame(input, renderer);
		} else {
			CustomFileRenderer custom_renderer(std::cout, "config/theme.json");
			if (!custom_renderer.IsLoadedSuccessfully()) {
				custom_renderer.RenderMessage(custom_renderer.WarningMessage());
			}
			RunGame(input, custom_renderer);
		}
	} catch (const std::exception& error) {
		std::cerr << "Fatal error: " << error.what() << '\n';
		return 1;
	}
	return 0;
}
