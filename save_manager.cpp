#include "save_manager.h"

#include <fstream>
#include <limits>
#include <stdexcept>

#include "skills/skill_factory.h"

using json = nlohmann::json;

int SaveManager::ReadInt(const json& value) const {
	if (!value.is_number_integer() || value < std::numeric_limits<int>::min() ||
		value > std::numeric_limits<int>::max()) {
		throw std::invalid_argument("Invalid integer in save");
	}
	return value.get<int>();
}

const json& SaveManager::ReadArray(const json& object, const char* key) const {
	const json& array = object.at(key);
	if (!array.is_array()) throw std::invalid_argument("Expected array in save");
	return array;
}

void SaveManager::LoadStatus(Robot& robot, const json& data) const {
	const int amount = ReadInt(data.at("amount"));
	const int kind = ReadInt(data.at("kind"));
	if (kind < 0 || kind >= GameField::kStatusKindCount ||
		kind == static_cast<int>(StatusKind::kItemPickup)) {
		throw std::invalid_argument("Invalid active status");
	}
	StatusKind status_kind = static_cast<StatusKind>(kind);
	int bonus = 0;
	if (status_kind == StatusKind::kAttackBoost) {
		bonus = ReadInt(data.at("bonus"));
	}
	robot.AddStatus(status_kind, amount, bonus);
}

json SaveManager::SaveField(const GameField& field) const {
	json cells = json::array();
	for (int row = 0; row < field.Height(); ++row) {
		for (int col = 0; col < field.Width(); ++col) {
			Position pos(row, col);
			json statuses = json::array();
			for (StatusKind kind : field.CellStatusesAt(pos)) {
				statuses.push_back(static_cast<int>(kind));
			}
			cells.push_back({{"passable", field.IsPassable(pos)}, {"statuses", statuses}});
		}
	}
	return {{"width", field.Width()}, {"height", field.Height()}, {"cells", cells}};
}

void SaveManager::LoadField(const json& data, GameField& field) const {
	const int width = field.Width();
	const int height = field.Height();
	const json& cells = ReadArray(data, "cells");
	if (cells.size() != static_cast<size_t>(width * height)) {
		throw std::invalid_argument("Invalid field size");
	}

	for (int row = 0; row < height; ++row) {
		for (int col = 0; col < width; ++col) {
			Position pos(row, col);
			const json& cell = cells[row * width + col];
			bool passable = cell.at("passable").get<bool>();
			if (!field.SetPassable(pos, passable)) {
				throw std::invalid_argument("Robot cannot occupy a wall");
			}
			const json& statuses = ReadArray(cell, "statuses");
			if (statuses.size() > GameField::kMaxStatusesPerCell || (!passable && !statuses.empty())) {
				throw std::invalid_argument("Invalid cell statuses");
			}
			for (const json& value : statuses) {
				int kind = ReadInt(value);
				if (kind < 0 || kind >= GameField::kStatusKindCount) {
					throw std::invalid_argument("Invalid cell status");
				}
				field.AddCellStatus(pos, static_cast<StatusKind>(kind));
			}
		}
	}
}

json SaveManager::SaveRobot(const Robot& robot, const Position& pos, bool is_player) const {
	json skills = json::array();
	for (int index = 0; index < robot.SkillCount(); ++index) {
		const ISkill& skill = robot.SkillAt(index);
		skills.push_back({{"kind", static_cast<int>(skill.Kind())},
				{"upgrade_level", skill.UpgradeLevel()}});
	}
	json statuses = json::array();
	for (int index = 0; index < robot.StatusCount(); ++index) {
		const IStatus& status = robot.StatusAt(index);
		json data = {{"kind", static_cast<int>(status.Kind())}, {"amount", status.Amount()}};
		if (status.Kind() == StatusKind::kAttackBoost) {
			data["bonus"] = status.AttackBonus();
		}
		statuses.push_back(data);
	}
	json items = json::array();
	const Inventory* inventory = robot.GetInventory();
	if (inventory) {
		for (int i = 0; i < inventory->Size(); ++i) {
			items.push_back(static_cast<int>(inventory->At(i).Kind()));
		}
	}
	return {{"is_player", is_player}, {"team", static_cast<int>(robot.GetTeam())},
			{"row", pos.Row()}, {"col", pos.Column()}, {"health", robot.Health()},
			{"max_health", robot.MaxHealth()}, {"attack", robot.BaseAttackPower()},
			{"energy", robot.Energy()}, {"max_energy", robot.MaxEnergy()},
			{"experience", robot.Experience()}, {"exp_next_rank", robot.ExperienceForNextRank()},
			{"rank", robot.Rank()}, {"pending_upgrades", robot.PendingUpgrades()},
			{"skills", skills}, {"statuses", statuses}, {"inventory", items}};
}

Robot* SaveManager::LoadRobot(const json& data, bool is_player) const {
	int team = ReadInt(data.at("team"));
	int health = ReadInt(data.at("health"));
	int max_health = ReadInt(data.at("max_health"));
	int attack = ReadInt(data.at("attack"));
	int energy = ReadInt(data.at("energy"));
	int max_energy = ReadInt(data.at("max_energy"));
	int experience = ReadInt(data.at("experience"));
	int exp_next = ReadInt(data.at("exp_next_rank"));
	int rank = ReadInt(data.at("rank"));
	int pending = ReadInt(data.at("pending_upgrades"));

	Robot* robot = new Robot(static_cast<Team>(team), max_health, attack,
		max_energy, exp_next, is_player);
	try {
		robot->RestoreState(health, energy, experience, rank, pending);

		const json& items = ReadArray(data, "inventory");
		if (is_player) {
			for (const json& item : items) {
				ItemKind kind = static_cast<ItemKind>(ReadInt(item));
				robot->GetInventory()->Add(kind);
			}
		} else if (!items.empty()) {
			throw std::invalid_argument("Only player has inventory");
		}

		for (const json& saved_skill : ReadArray(data, "skills")) {
			int kind = ReadInt(saved_skill.at("kind"));
			int upgrades = ReadInt(saved_skill.at("upgrade_level"));
			if (kind < 0 || kind >= static_cast<int>(SkillFactory::kAllKinds.size())) {
				throw std::invalid_argument("Invalid skill");
			}
			robot->AddSkill(static_cast<SkillKind>(kind), upgrades);
		}

		if ((is_player || robot->GetTeam() == Team::kEnemy) && robot->SkillCount() == 0) {
			throw std::invalid_argument("Robot has no starting skill");
		}
		bool seen[GameField::kStatusKindCount] = {};
		for (const json& saved_status : ReadArray(data, "statuses")) {
			int kind = ReadInt(saved_status.at("kind"));
			if (kind < 0 || kind >= GameField::kStatusKindCount || seen[kind]) {
				throw std::invalid_argument("Invalid or duplicate robot status");
			}
			seen[kind] = true;
			LoadStatus(*robot, saved_status);
		}
	} catch (...) {
		delete robot;
		throw;
	}
	return robot;
}

json SaveManager::SaveModifiers(const GameModifiers& modifiers) const {
	return {{"difficulty", static_cast<int>(modifiers.GetDifficulty())},
			{"one_skill_per_turn", modifiers.OneSkillPerTurn()},
			{"random_status_each_turn", modifiers.RandomStatusEachTurn()},
			{"keep_statuses_on_next_level", modifiers.KeepStatusesOnNextLevel()},
			{"forbid_skill_upgrades", modifiers.ForbidSkillUpgrades()}};
}

GameModifiers SaveManager::LoadModifiers(const json& data, int version) const {
	int difficulty = ReadInt(data.at("difficulty"));
	if ((version == 2 || data.contains("enemy_rank_bonus")) &&
		ReadInt(data.at("enemy_rank_bonus")) != difficulty) {
		throw std::invalid_argument("Invalid difficulty");
	}
	return GameModifiers(static_cast<Difficulty>(difficulty),
		data.at("one_skill_per_turn").get<bool>(),
		data.at("random_status_each_turn").get<bool>(),
		data.at("keep_statuses_on_next_level").get<bool>(),
		data.at("forbid_skill_upgrades").get<bool>());
}

void SaveManager::Save(const Level& level, const GameModifiers& modifiers, int level_number,
	const std::string& mode) const {
	const GameField& field = level.GetGameField();
	json robots = json::array();
	for (int index = 0; index < level.RobotCount(); ++index) {
		const Robot& robot = level.RobotAt(index);
		if (robot.IsAlive()) {
			robots.push_back(SaveRobot(robot, field.PositionOf(robot), &robot == &level.Player()));
		}
	}
	json root = {{"version", kSaveFormatVersion}, {"mode", mode}, {"level_number", level_number},
			{"skill_used_this_turn", level.SkillUsedThisTurn()},
			{"modifiers", SaveModifiers(modifiers)}, {"field", SaveField(field)},
			{"robots", robots}};
	std::ofstream file(kSaveFile);
	if (!file) throw std::runtime_error("Cannot open save file");
	file << root.dump(2);
	file.close();
	if (!file) throw std::runtime_error("Cannot write save file");
}

Level* SaveManager::Load(GameModifiers& modifiers, int& level_number, std::string& mode, Robot*& loaded_player) const {
	std::ifstream file(kSaveFile);
	if (!file) throw std::runtime_error("Save file not found");
	json root;
	file >> root;
	const int version = ReadInt(root.at("version"));
	if (version != 2 && version != kSaveFormatVersion) {
		throw std::runtime_error("Unsupported save version");
	}

	int saved_number = ReadInt(root.at("level_number"));
	std::string saved_mode = root.at("mode").get<std::string>();
	if (saved_number < 1 ||
		(saved_mode != "fixed" && saved_mode != "random" && saved_mode != "endless")) {
		throw std::invalid_argument("Invalid level or mode");
	}
	GameModifiers saved_modifiers = LoadModifiers(root.at("modifiers"), version);

	const json& field_data = root.at("field");
	const int width = ReadInt(field_data.at("width"));
	const int height = ReadInt(field_data.at("height"));
	const json& robots = ReadArray(root, "robots");
	if (robots.empty() || !robots[0].at("is_player").get<bool>()) {
		throw std::invalid_argument("Save must contain player");
	}
	const json& player = robots[0];
	Position player_pos(ReadInt(player.at("row")), ReadInt(player.at("col")));
	Robot* player_robot = LoadRobot(player, true);
	Level* level = nullptr;
	try {
		level = new Level(width, height, *player_robot, player_pos);
	} catch (...) {
		delete player_robot;
		throw;
	}
	try {
		LoadField(field_data, level->GetGameField());
		for (size_t robot_index = 1; robot_index < robots.size(); ++robot_index) {
			const json& bot = robots[robot_index];
			if (bot.at("is_player").get<bool>()) throw std::invalid_argument("Multiple players");
			Position pos(ReadInt(bot.at("row")), ReadInt(bot.at("col")));
			level->AddRobot(LoadRobot(bot, false), pos);
		}
		level->SetSkillUsedThisTurn(root.at("skill_used_this_turn").get<bool>());
		mode = saved_mode;
		modifiers = saved_modifiers;
		level_number = saved_number;
		loaded_player = player_robot;
	} catch (...) {
		delete level;
		delete player_robot;
		throw;
	}
	return level;
}
