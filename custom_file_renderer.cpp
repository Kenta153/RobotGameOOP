#include "custom_file_renderer.h"

#include <fstream>
#include <cctype>

#include "json.hpp"
#include "layout_symbols.h"

using json = nlohmann::json;

CustomFileRenderer::CustomFileRenderer(std::ostream& output, const std::string& theme_file_path)
	: ConsoleRenderer(output) {
	InitDefaults();
	loaded_successfully_ = LoadFromJson(theme_file_path);
}

bool CustomFileRenderer::IsLoadedSuccessfully() const { return loaded_successfully_; }

const std::string& CustomFileRenderer::WarningMessage() const { return warning_message_; }

std::string CustomFileRenderer::RenderCellToken(const Level& level, const Position& position,
	const ISkill* active_skill, const Position& player_position) const {
	const ModeTheme& theme = themes_[static_cast<int>(CurrentMode())];
	EntityStyle style = theme.floor;
	switch (CellKindAt(level, position)) {
		case CellKind::kPlayer: style = theme.player; break;
		case CellKind::kEnemy: style = theme.enemy; break;
		case CellKind::kFriend: style = theme.friend_robot; break;
		case CellKind::kWall: style = theme.wall; break;
		case CellKind::kStatus: style = theme.status_cell; break;
		case CellKind::kFloor: break;
	}

	if (active_skill != nullptr && IsInSkillRange(level, position, *active_skill, player_position)) {
		return style.ansi_color + "\033[41m" + style.symbol + "\033[0m";
	}
	if (style.ansi_color.empty()) {
		return std::string(1, style.symbol);
	}
	return style.ansi_color + style.symbol + "\033[0m";
}

void CustomFileRenderer::InitDefaults() {
	ModeTheme base{{LayoutSymbols::kPlayer, "\033[1;32m"},
			{LayoutSymbols::kEnemy, "\033[1;31m"},
			{LayoutSymbols::kFriend, "\033[1;36m"},
			{LayoutSymbols::kWall, "\033[37m"},
			{LayoutSymbols::kFloor, ""},
			{LayoutSymbols::kFloor, "\033[33m"}};

	for (RenderMode mode : kModes) {
		int index = static_cast<int>(mode);
		themes_[index] = base;
		ApplyModeHighlight(themes_[index], mode);
	}
}

bool CustomFileRenderer::LoadFromJson(const std::string& file_path) {
	std::ifstream file(file_path);
	if (!file.is_open()) {
		warning_message_ = "Theme file not found (" + file_path + "). Using default theme.";
		return false;
	}

	json parsed;
	try {
		file >> parsed;
	} catch (const std::exception&) {
		warning_message_ = "Invalid JSON in theme file. Using default theme.";
		return false;
	}

	if (!parsed.is_object()) {
		warning_message_ = "Theme root must be a JSON object. Using default theme.";
		return false;
	}

	for (RenderMode mode : kModes) {
		int index = static_cast<int>(mode);
		if (mode != RenderMode::kStandard) {
			themes_[index] = themes_[static_cast<int>(RenderMode::kStandard)];
			ApplyModeHighlight(themes_[index], mode);
		}
		const std::string mode_key = ModeToKey(mode);
		if (!parsed.contains(mode_key) || !parsed[mode_key].is_object()) {
			continue;
		}
		const json& section = parsed[mode_key];
		ModeTheme& target = themes_[index];

		ReadEntity(section, "player", target.player);
		ReadEntity(section, "enemy", target.enemy);
		ReadEntity(section, "friend", target.friend_robot);
		ReadEntity(section, "wall", target.wall);
		ReadEntity(section, "floor", target.floor);
		ReadEntity(section, "status_cell", target.status_cell);
	}

	warning_message_.clear();
	return true;
}

std::string CustomFileRenderer::ColorNameToAnsi(const std::string& color_name) const {
	if (color_name == "red") return "\033[1;31m";
	if (color_name == "green") return "\033[1;32m";
	if (color_name == "yellow") return "\033[1;33m";
	if (color_name == "blue") return "\033[1;34m";
	if (color_name == "magenta") return "\033[1;35m";
	if (color_name == "cyan") return "\033[1;36m";
	if (color_name == "white") return "\033[1;37m";
	return "";
}

std::string CustomFileRenderer::ModeToKey(RenderMode mode) const {
	switch (mode) {
		case RenderMode::kStandard:
			return "standard";
		case RenderMode::kEnemies:
			return "enemies";
		case RenderMode::kWalls:
			return "walls";
		case RenderMode::kStatusCells:
			return "status_cells";
	}
	return "standard";
}

void CustomFileRenderer::ApplyModeHighlight(ModeTheme& theme, RenderMode mode) const {
	if (mode == RenderMode::kEnemies) theme.enemy.ansi_color = "\033[1;41m";
	if (mode == RenderMode::kWalls) theme.wall.ansi_color = "\033[1;44m";
	if (mode == RenderMode::kStatusCells) theme.status_cell.ansi_color = "\033[1;45m";
}

void CustomFileRenderer::ReadEntity(const json& section, const char* key, EntityStyle& dest) const {
	if (!section.contains(key) || !section[key].is_object()) return;
	const json& item = section[key];
	if (item.contains("symbol") && item["symbol"].is_string()) {
		std::string symbol = item["symbol"].get<std::string>();
		if (symbol.size() == 1 && std::isprint(static_cast<unsigned char>(symbol[0]))) {
			dest.symbol = symbol[0];
		}
	}
	if (item.contains("color") && item["color"].is_string()) {
		dest.ansi_color = ColorNameToAnsi(item["color"].get<std::string>());
	}
}
