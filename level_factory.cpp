#include "level_factory.h"

#include <algorithm>
#include <cstdlib>
#include <optional>
#include <limits>
#include <stdexcept>

#include "layout_symbols.h"
#include "path_finder.h"
#include "skills/skill_factory.h"

Level* LevelFactory::CreateFromLayout(const std::vector<std::string>& layout, Robot& player,
	int enemy_rank,
	int status_density_percent) const {
	ValidateLayout(layout);
	const int height = static_cast<int>(layout.size());
	const int width = static_cast<int>(layout.front().size());

	std::optional<Position> player_position;
	for (int row = 0; row < height; ++row) {
		for (int column = 0; column < width; ++column) {
			const Position position(row, column);
			const char symbol = layout[row][column];
			if (symbol == LayoutSymbols::kPlayer) {
				if (player_position.has_value()) {
					throw std::invalid_argument("Layout contains more than one player");
				}
				player_position = position;
			}
		}
	}
	if (!player_position.has_value()) {
		throw std::invalid_argument("Layout contains no player");
	}

	Level* level = new Level(width, height, player, *player_position);
	try {
		GameField& field = level->GetGameField();
		BuildField(field, layout);
		field.GenerateCellStatuses(status_density_percent);
		for (int row = 0; row < height; ++row) {
			for (int column = 0; column < width; ++column) {
				char symbol = layout[row][column];
				if (symbol == LayoutSymbols::kEnemy || symbol == LayoutSymbols::kFriend) {
					level->AddRobot(CreateRobot(symbol, enemy_rank), Position(row, column));
				}
			}
		}
	} catch (...) {
		delete level;
		throw;
	}
	return level;
}

Level* LevelFactory::CreateRandom(int level_number, const GameModifiers& modifiers, Robot& player) const {
	if (level_number < 1) throw std::invalid_argument("Invalid level number");
	const int size = kRandomBaseSize + std::min(kRandomMaxSize - kRandomBaseSize, level_number);
	std::vector<std::string> layout(size, std::string(size, LayoutSymbols::kFloor));

	for (int i = 0; i < size; ++i) {
		layout[0][i] = LayoutSymbols::kWall;
		layout[size - 1][i] = LayoutSymbols::kWall;
		layout[i][0] = LayoutSymbols::kWall;
		layout[i][size - 1] = LayoutSymbols::kWall;
	}

	const int wall_count = (size * size) / kRandomWallAreaDivisor;
	for (int wall = 0; wall < wall_count; ++wall) {
		const int row = 1 + std::rand() % (size - 2);
		const int column = 1 + std::rand() % (size - 2);
		if (row > kPlayerSafeZoneRadius || column > kPlayerSafeZoneRadius) {
			layout[row][column] = LayoutSymbols::kWall;
		}
	}

	layout[kPlayerSpawnCoord][kPlayerSpawnCoord] = LayoutSymbols::kPlayer;

	GameField layout_field(size, size);
	BuildField(layout_field, layout);
	PathFinder path_finder(layout_field);
	const auto reachable = path_finder.ReachableCells(Position(kPlayerSpawnCoord, kPlayerSpawnCoord));

	const int enemy_count = kRandomBaseEnemies +
		std::min(kRandomMaxEnemies - kRandomBaseEnemies, level_number);
	int placed = 0;
	int attempts = 0;
	while (placed < enemy_count && attempts < kEnemySpawnAttempts) {
		++attempts;
		const int row = 1 + std::rand() % (size - 2);
		const int column = 1 + std::rand() % (size - 2);
		if (reachable[layout_field.IndexOf(Position(row, column))] &&
			layout[row][column] == LayoutSymbols::kFloor && row + column > kEnemyMinSpawnDistance) {
			layout[row][column] = LayoutSymbols::kEnemy;
			++placed;
		}
	}

	if (placed == 0) {
		layout[2][2] = LayoutSymbols::kEnemy;
	}

	if (level_number % kFriendSpawnInterval == 0) {
		for (int attempt = 0; attempt < kFriendSpawnAttempts; ++attempt) {
			const int row = 1 + std::rand() % (size - 2);
			const int column = 1 + std::rand() % (size - 2);
			if (reachable[layout_field.IndexOf(Position(row, column))] &&
				layout[row][column] == LayoutSymbols::kFloor) {
				layout[row][column] = LayoutSymbols::kFriend;
				break;
			}
		}
	}

	const int max_rank_bonus = std::numeric_limits<int>::max() - level_number;
	const int rank_bonus = std::min(modifiers.EnemyRankBonus(), max_rank_bonus);
	const int enemy_rank = level_number + rank_bonus;
	const int max_density_steps = kMaxExtraStatusDensity / kStatusDensityStep;
	const int density_steps = std::min(max_density_steps, level_number - 1);
	const int extra_status_density = density_steps * kStatusDensityStep;
	return CreateFromLayout(layout, player, enemy_rank, extra_status_density);
}

Robot* LevelFactory::CreatePlayer() const {
	return new Robot(Team::kPlayer, kPlayerMaxHealthDefault, kPlayerAttackPowerDefault,
		kPlayerMaxEnergyDefault, kPlayerExpNextRankDefault, true);
}

Robot* LevelFactory::CreateRobot(char symbol, int enemy_rank) const {
	switch (symbol) {
		case LayoutSymbols::kEnemy: {
			Robot* enemy = new Robot(Team::kEnemy, kEnemyMaxHealthDefault, kEnemyAttackPowerDefault,
				kEnemyMaxEnergyDefault, kEnemyExpNextRankDefault);
			try {
				const SkillKind kind =
					(std::rand() % kEnemySkillVariants == 0) ? SkillKind::kHeal : SkillKind::kTeleport;
				enemy->AddSkill(kind);
				if (enemy_rank > 1) {
					enemy->PromoteToRank(enemy_rank);
				}
			} catch (...) {
				delete enemy;
				throw;
			}
			return enemy;
		}
		case LayoutSymbols::kFriend:
			return new Robot(Team::kPlayer, kFriendMaxHealthDefault, kFriendAttackPowerDefault,
			kFriendMaxEnergyDefault, kFriendExpNextRankDefault);
		default:
			throw std::invalid_argument(std::string("Unknown layout symbol: ") + symbol);
	}
}

void LevelFactory::ValidateLayout(const std::vector<std::string>& layout) const {
	if (layout.empty() || layout.size() > GameField::kMaxSize ||
		layout.front().size() > GameField::kMaxSize) {
		throw std::invalid_argument("Invalid level layout size");
	}
	for (const std::string& line : layout) {
		for (char symbol : line) {
			if (symbol != LayoutSymbols::kWall && symbol != LayoutSymbols::kFloor &&
				symbol != LayoutSymbols::kPlayer && symbol != LayoutSymbols::kEnemy &&
				symbol != LayoutSymbols::kFriend) {
				throw std::invalid_argument("Unknown layout symbol");
			}
		}
		if (line.size() != layout.front().size()) {
			throw std::invalid_argument("Level layout is not rectangular");
		}
	}
}

void LevelFactory::BuildField(GameField& field, const std::vector<std::string>& layout) const {
	for (int row = 0; row < field.Height(); ++row) {
		for (int column = 0; column < field.Width(); ++column) {
			if (layout[row][column] == LayoutSymbols::kWall) {
				field.SetPassable(Position(row, column), false);
			}
		}
	}
}
