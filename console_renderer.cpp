#include "console_renderer.h"

#include <algorithm>
#include <iomanip>

#include "layout_symbols.h"
#include "skills/skill_factory.h"

ConsoleRenderer::ConsoleRenderer(std::ostream& output) : output_(output) {}

void ConsoleRenderer::Render(const Level& level) const {
	output_ << '\n';
	RenderGameField(level, nullptr);
	RenderPlayerStatus(level);
}

void ConsoleRenderer::RenderSkillRange(const Level& level,
	const ISkill& skill) const {
	output_ << '\n';
	RenderGameField(level, &skill);
	RenderPlayerStatus(level);
}

void ConsoleRenderer::RenderResult(GameResult result) const {
	switch (result) {
		case GameResult::kVictory:
			output_ << "Victory: all enemy robots are destroyed!\n";
			break;
		case GameResult::kDefeat:
			output_ << "Defeat: your robot is destroyed.\n";
			break;
		case GameResult::kExited:
			output_ << "Returned to main menu.\n";
			break;
		case GameResult::kContinue:
		case GameResult::kSaveRequested:
		case GameResult::kLoadRequested:
			break;
	}
}

void ConsoleRenderer::RenderVisualizationMenu() const {
	output_ << "\nSelect visualization:\n"
		<< "1 - Standard renderer\n"
		<< "2 - Custom renderer\n";
}

void ConsoleRenderer::RenderLogMenu() const {
	output_ << "Select logging levels (enter numbers separated by space, e.g. '1 3', "
		"or '0' for none):\n"
		<< "0 - No logging\n"
		<< "1 - App Info\n"
		<< "2 - Game Info\n"
		<< "3 - App Errors\n"
		<< "4 - Game Errors\n"
		<< "5 - All\n"
		<< "Your choice: ";
}

void ConsoleRenderer::RenderGameModeMenu(int random_level_count) const {
	output_ << "\nSelect game mode:\n"
		<< "1 - Fixed levels from files\n"
		<< "2 - Random levels (" << random_level_count << " levels)\n"
		<< "3 - Endless mode\n";
}

void ConsoleRenderer::RenderMainMenu() const {
	output_ << "\n=== ROBOT GAME ===\n"
		<< "1 - New game\n"
		<< "2 - Load game\n"
		<< "3 - Exit\n";
}

void ConsoleRenderer::RenderDifficultyMenu() const {
	output_ << "\nSelect difficulty:\n"
		<< "1 - Easy\n"
		<< "2 - Normal\n"
		<< "3 - Hard\n";
}

void ConsoleRenderer::RenderStartingSkillMenu() const {
	SkillFactory factory;
	output_ << "Choose your starting skill:\n";
	for (int i = 0; i < static_cast<int>(SkillFactory::kAllKinds.size()); ++i) {
		output_ << (i + 1) << " - "
			<< factory.NameOf(SkillFactory::kAllKinds[i]) << '\n';
	}
}

void ConsoleRenderer::RenderSkillsMenu(const Robot& robot) const {
	output_ << "Skills:\n";
	for (int index = 0; index < robot.SkillCount(); ++index) {
		output_ << (index + 1) << " - " << robot.SkillAt(index).Name() << '\n';
	}
}

void ConsoleRenderer::RenderInventoryMenu(const Inventory& inventory) const {
	output_ << "Inventory:\n";
	for (int i = 0; i < inventory.Size(); ++i) {
		output_ << (i + 1) << " - " << inventory.At(i).Name() << '\n';
	}
}

void ConsoleRenderer::RenderUpgradeMenu(
	const std::vector<std::string>& options) const {
	output_ << "Rank up! Choose:\n";
	for (int i = 0; i < static_cast<int>(options.size()); ++i) {
		output_ << (i + 1) << " - " << options[i] << '\n';
	}
}

void ConsoleRenderer::RenderActionPrompt(const KeyConfig& keys) const {
	output_ << "Move: " << keys.KeyFor(PlayerCommand::kMoveUp) << '/'
		<< keys.KeyFor(PlayerCommand::kMoveLeft) << '/'
		<< keys.KeyFor(PlayerCommand::kMoveDown) << '/'
		<< keys.KeyFor(PlayerCommand::kMoveRight)
		<< " | Skill: " << keys.KeyFor(PlayerCommand::kUseSkill)
		<< " | Item: " << keys.KeyFor(PlayerCommand::kUseItem)
		<< " | View: " << keys.KeyFor(PlayerCommand::kSwitchView)
		<< " | Wait: " << keys.KeyFor(PlayerCommand::kWait)
		<< " | Save: " << keys.KeyFor(PlayerCommand::kSave)
		<< " | Load: " << keys.KeyFor(PlayerCommand::kLoad)
		<< " | Quit: " << keys.KeyFor(PlayerCommand::kQuit) << ": ";
}

void ConsoleRenderer::RenderChoicePrompt(int option_count) const {
	output_ << "Your choice (1-" << option_count << "): ";
}

void ConsoleRenderer::RenderTargetPrompt() const {
	output_ << "Target (row column): ";
}

void ConsoleRenderer::RenderMessage(const std::string& message) const {
	output_ << message << '\n';
}

RenderMode ConsoleRenderer::CurrentMode() const { return mode_; }

std::string ConsoleRenderer::RenderCellToken(const Level& level,
	const Position& position,
	const ISkill* active_skill, const Position& player_position) const {
	const char symbol = SymbolAt(level, position);
	if (IsHighlighted(level, position, active_skill, player_position)) {
		return std::string("\033[1;41m") + symbol + "\033[0m";
	}
	return std::string(1, symbol);
}

ConsoleRenderer::CellKind ConsoleRenderer::CellKindAt(const Level& level,
	const Position& position) const {
	const GameField& field = level.GetGameField();
	const Robot* occupant = field.OccupantAt(position);
	if (occupant == &level.Player()) return CellKind::kPlayer;
	if (occupant != nullptr) {
		return occupant->IsHostileTo(level.Player()) ? CellKind::kEnemy : CellKind::kFriend;
	}
	if (!field.IsPassable(position)) return CellKind::kWall;
	if (field.HasStatuses(position)) return CellKind::kStatus;
	return CellKind::kFloor;
}

char ConsoleRenderer::SymbolAt(const Level& level, const Position& position) const {
	switch (CellKindAt(level, position)) {
		case CellKind::kPlayer: return LayoutSymbols::kPlayer;
		case CellKind::kEnemy: return LayoutSymbols::kEnemy;
		case CellKind::kFriend: return LayoutSymbols::kFriend;
		case CellKind::kWall: return LayoutSymbols::kWall;
		case CellKind::kStatus:
		case CellKind::kFloor: return LayoutSymbols::kFloor;
	}
	return LayoutSymbols::kFloor;
}

void ConsoleRenderer::RenderGameField(const Level& level,
	const ISkill* active_skill) const {
	const GameField& game_field = level.GetGameField();
	Position player_position(-1, -1);
	if (active_skill != nullptr) player_position = game_field.PositionOf(level.Player());
	output_ << "   ";
	for (int column = 0; column < game_field.Width(); ++column) {
		output_ << std::setw(kCoordinateWidth) << column;
	}
	output_ << '\n';

	for (int row = 0; row < game_field.Height(); ++row) {
		output_ << std::setw(kCoordinateWidth) << row << ' ';
		for (int column = 0; column < game_field.Width(); ++column) {
			const Position position(row, column);
			output_ << ' ' << RenderCellToken(level, position, active_skill, player_position);
		}
		output_ << '\n';
	}
}

void ConsoleRenderer::RenderPlayerStatus(const Level& level) const {
	const Robot& player = level.Player();
	output_ << "Rank " << player.Rank() << " | HP " << player.Health() << '/'
		<< player.MaxHealth() << " | Energy " << player.Energy() << '/'
		<< player.MaxEnergy() << " | Exp " << player.Experience() << '/'
		<< player.ExperienceForNextRank() << " | Attack "
		<< player.AttackPower() << " | Enemies: "
		<< level.CountAliveEnemies() << '\n';
	output_ << "Statuses: ";
	if (player.StatusCount() == 0) {
		output_ << "none";
	}
	for (int index = 0; index < player.StatusCount(); ++index) {
		output_ << player.StatusAt(index).Name() << "; ";
	}
	output_ << '\n';
}

void ConsoleRenderer::SwitchMode() {
	std::size_t next_mode = static_cast<std::size_t>(mode_) + 1;
	if (next_mode == kModes.size()) next_mode = 0;
	mode_ = kModes[next_mode];
}

bool ConsoleRenderer::IsHighlighted(const Level& level,
	const Position& position,
	const ISkill* active_skill, const Position& player_position) const {
	if (active_skill != nullptr) {
		return IsInSkillRange(level, position, *active_skill, player_position);
	}
	const GameField& field = level.GetGameField();
	switch (mode_) {
		case RenderMode::kEnemies: {
			const Robot* occupant = field.OccupantAt(position);
			return occupant != nullptr && occupant->IsHostileTo(level.Player());
		}
		case RenderMode::kWalls:
			return !field.IsPassable(position);
		case RenderMode::kStatusCells:
			return field.HasStatuses(position);
		default:
			return false;
	}
}

bool ConsoleRenderer::IsInSkillRange(const Level& level,
	const Position& position,
	const ISkill& skill, const Position& player_position) const {
	const GameField& field = level.GetGameField();
	const long long distance = player_position.DistanceTo(position);
	if (distance < 1 || distance > skill.Range()) {
		return false;
	}
	if (skill.Kind() == SkillKind::kTeleport) {
		return field.IsPassable(position) && !field.IsOccupied(position);
	}
	return field.IsPassable(position);
}
