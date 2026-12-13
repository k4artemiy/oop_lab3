#pragma once

#include <string>
#include <vector>
#include "../common/CellPosition.hpp"
#include "../core/GameProgress.hpp"
#include "../core/LevelController.hpp"
#include "../field/Cell.hpp"
#include "../input/GameCommand.hpp"
#include "../input/KeyBindings.hpp"
#include "../input/OptionCommands.hpp"
#include "DisplayMode.hpp"

using Frame = std::vector<std::string>;

class Renderer {
private:
	std::vector<DisplayMode> display_modes_ = {
		DisplayMode::kDefault, DisplayMode::kEnemies, DisplayMode::kAllies,
		DisplayMode::kWalls, DisplayMode::kStatusCells, DisplayMode::kAll
	};
	size_t display_mode_index_ = 0;
	OptionCommands option_commands_;

	size_t visible_len(const std::string& text) const;
	bool highlights(DisplayMode feature) const;
	std::string get_display_mode_name() const;

	std::string key_label(GameCommand command, const KeyBindings& key_bindings) const;
	std::string option_label(size_t option_index, const KeyBindings& key_bindings) const;
	std::string describe_robot(bool is_player, bool is_enemy, int id) const;

	char get_cell_symbol(const Cell& cell) const;
	std::string get_cell_color(const Cell& cell) const;

	void add_error_lines(Frame& lines, const ActionsLog& actions_log) const;
	void add_action_lines(Frame& lines, const ActionsLog& actions_log) const;

	Frame render_field(const LevelController& level) const;
	std::string describe_level(const GameProgress& progress) const;

	Frame render_basic_ui(const LevelController& level, const GameProgress& progress) const;
	Frame render_ability_ui(const LevelController& level, const KeyBindings& key_bindings) const;
	Frame render_controls_ui(const LevelController& level, const GameProgress& progress,
		const KeyBindings& key_bindings) const;
	void render_all(const std::vector<Frame>& frames) const;

protected:
	virtual void customize(DisplayMode, char, char&, std::string&) const {}

public:
	virtual ~Renderer() = default;
	virtual std::string get_warning() const { return {}; }
	void render_modes(const KeyBindings& keys) const;
	void cycle_display_mode();

	void render(const LevelController& level, const GameProgress& progress, const KeyBindings& key_bindings) const;
	void render_main_menu(const KeyBindings& key_bindings, const std::string& mode = "") const;
	void render_notice(const std::vector<std::string>& lines) const;
};
