#ifndef ROBOT_GAME_LEVEL_FACTORY_H_
#define ROBOT_GAME_LEVEL_FACTORY_H_

#include <string>
#include <vector>

#include "game_modifiers.h"
#include "level.h"
#include "robot.h"

class LevelFactory {
public:
	Robot* CreatePlayer() const;
	Level* CreateFromLayout(const std::vector<std::string>& layout, Robot& player,
		int enemy_rank, int status_density_percent) const;
	Level* CreateRandom(int level_number, const GameModifiers& modifiers, Robot& player) const;

private:
	static constexpr int kEnemySkillVariants = 2;

	static constexpr int kRandomBaseSize = 8;
	static constexpr int kRandomMaxSize = 16;
	static constexpr int kRandomWallAreaDivisor = 8;
	static constexpr int kPlayerSafeZoneRadius = 2;
	static constexpr int kPlayerSpawnCoord = 1;
	static constexpr int kRandomBaseEnemies = 2;
	static constexpr int kRandomMaxEnemies = 10;
	static constexpr int kEnemySpawnAttempts = 200;
	static constexpr int kEnemyMinSpawnDistance = 4;
	static constexpr int kFriendSpawnAttempts = 50;
	static constexpr int kFriendSpawnInterval = 2;
	static constexpr int kStatusDensityStep = 10;
	static constexpr int kMaxExtraStatusDensity = 60;

	static constexpr int kPlayerMaxHealthDefault = 100;
	static constexpr int kPlayerAttackPowerDefault = 15;
	static constexpr int kPlayerMaxEnergyDefault = 20;
	static constexpr int kPlayerExpNextRankDefault = 30;

	static constexpr int kEnemyMaxHealthDefault = 40;
	static constexpr int kEnemyAttackPowerDefault = 8;
	static constexpr int kEnemyMaxEnergyDefault = 12;
	static constexpr int kEnemyExpNextRankDefault = 20;

	static constexpr int kFriendMaxHealthDefault = 60;
	static constexpr int kFriendAttackPowerDefault = 6;
	static constexpr int kFriendMaxEnergyDefault = 10;
	static constexpr int kFriendExpNextRankDefault = 20;

	Robot* CreateRobot(char symbol, int enemy_rank) const;
	void BuildField(GameField& field, const std::vector<std::string>& layout) const;
	void ValidateLayout(const std::vector<std::string>& layout) const;
};

#endif  // ROBOT_GAME_LEVEL_FACTORY_H_
