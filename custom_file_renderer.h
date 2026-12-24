#ifndef ROBOT_GAME_CUSTOM_FILE_RENDERER_H_
#define ROBOT_GAME_CUSTOM_FILE_RENDERER_H_

#include <ostream>
#include <string>

#include "console_renderer.h"
#include "mode_theme.h"
#include "json.hpp"

class CustomFileRenderer : public ConsoleRenderer {
public:
	CustomFileRenderer(std::ostream& output, const std::string& theme_file_path);

	bool IsLoadedSuccessfully() const;
	const std::string& WarningMessage() const;

protected:
	std::string RenderCellToken(const Level& level, const Position& position,
		const ISkill* active_skill, const Position& player_position) const override;

private:
	void InitDefaults();
	bool LoadFromJson(const std::string& file_path);
	std::string ColorNameToAnsi(const std::string& color_name) const;
	std::string ModeToKey(RenderMode mode) const;
	void ApplyModeHighlight(ModeTheme& theme, RenderMode mode) const;
	void ReadEntity(const nlohmann::json& section, const char* key, EntityStyle& dest) const;

	ModeTheme themes_[kModes.size()];
	bool loaded_successfully_ = false;
	std::string warning_message_;
};

#endif  // ROBOT_GAME_CUSTOM_FILE_RENDERER_H_
