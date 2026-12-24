#ifndef ROBOT_GAME_CONSOLE_RENDERER_H_
#define ROBOT_GAME_CONSOLE_RENDERER_H_

#include <array>
#include <ostream>
#include <string>
#include <vector>

#include "config/key_config.h"
#include "game_result.h"
#include "inventory.h"
#include "level.h"
#include "position.h"
#include "render_mode.h"
#include "skills/iskill.h"

class ConsoleRenderer {
public:
	explicit ConsoleRenderer(std::ostream& output);
	virtual ~ConsoleRenderer() = default;

	void Render(const Level& level) const;
	void RenderSkillRange(const Level& level, const ISkill& skill) const;
	void RenderResult(GameResult result) const;
	void RenderVisualizationMenu() const;
	void RenderLogMenu() const;
	void RenderGameModeMenu(int random_level_count) const;
	void RenderMainMenu() const;
	void RenderDifficultyMenu() const;
	void RenderStartingSkillMenu() const;
	void RenderSkillsMenu(const Robot& robot) const;
	void RenderInventoryMenu(const Inventory& inventory) const;
	void RenderUpgradeMenu(const std::vector<std::string>& options) const;
	void RenderActionPrompt(const KeyConfig& keys) const;
	void RenderChoicePrompt(int option_count) const;
	void RenderTargetPrompt() const;
	void RenderMessage(const std::string& message) const;
	void SwitchMode();

protected:
	static constexpr std::array<RenderMode, 4> kModes = {RenderMode::kStandard,
		RenderMode::kEnemies, RenderMode::kWalls, RenderMode::kStatusCells};
	enum class CellKind { kPlayer, kEnemy, kFriend, kWall, kFloor, kStatus };
	CellKind CellKindAt(const Level& level, const Position& position) const;
	RenderMode CurrentMode() const;
	virtual std::string RenderCellToken(const Level& level,
		const Position& position,
		const ISkill* active_skill, const Position& player_position) const;
	bool IsInSkillRange(const Level& level, const Position& position,
		const ISkill& skill, const Position& player_position) const;

private:
	static constexpr int kCoordinateWidth = 2;

	RenderMode mode_ = RenderMode::kStandard;
	std::ostream& output_;

	char SymbolAt(const Level& level, const Position& position) const;
	void RenderGameField(const Level& level, const ISkill* active_skill) const;
	void RenderPlayerStatus(const Level& level) const;
	bool IsHighlighted(const Level& level, const Position& position,
		const ISkill* active_skill, const Position& player_position) const;
};

#endif  // ROBOT_GAME_CONSOLE_RENDERER_H_
