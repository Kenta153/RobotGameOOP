#ifndef ROBOT_GAME_LEVEL_H_
#define ROBOT_GAME_LEVEL_H_

#include <vector>

#include "field/game_field.h"
#include "position.h"
#include "robot.h"

class Level {
public:
	Level(int width, int height, Robot& player, const Position& player_position);
	~Level();
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	GameField& GetGameField();
	const GameField& GetGameField() const;
	Robot& Player();
	const Robot& Player() const;
	std::vector<Robot*> AliveRobots();
	int RobotCount() const;
	const Robot& RobotAt(int index) const;
	int CountAliveEnemies() const;
	bool IsPlayerAlive() const;
	bool IsCompleted() const;
	void ClearDeadFromField();
	void RemoveDeadRobots();

	bool SkillUsedThisTurn() const;
	void SetSkillUsedThisTurn(bool used);

private:
	friend class LevelFactory;
	friend class SaveManager;
	void AddRobot(Robot* robot, const Position& position);
	void PlaceAndStore(Robot* robot, const Position& position);

	GameField game_field_;
	std::vector<Robot*> robots_;
	bool skill_used_this_turn_ = false;
};

#endif
