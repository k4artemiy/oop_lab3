#include "Renderer.hpp"

#include <algorithm>
#include <iostream>

#include "../abilities/LevelUpOptions.hpp"
#include "../common/constants.hpp"
#include "../entities/Robot.hpp"
#include "../field/Field.hpp"

size_t Renderer::visible_len(const std::string& text) const {
	size_t length = 0;
	bool in_escape_sequence = false;
	for (const char symbol : text) {
		if (symbol == '\033') {
			in_escape_sequence = true;
		} else if (in_escape_sequence) {
			if (symbol == 'm') {
				in_escape_sequence = false;
			}
		} else {
			length++;
		}
	}
	return length;
}

void Renderer::cycle_display_mode() {
	display_mode_index_ = (display_mode_index_ + 1) % display_modes_.size();
}

bool Renderer::highlights(const DisplayMode feature) const {
	const DisplayMode current_mode = display_modes_[display_mode_index_];
	return current_mode == feature || current_mode == DisplayMode::kAll;
}

std::string Renderer::get_display_mode_name() const {
	switch (display_modes_[display_mode_index_]) {
		case DisplayMode::kDefault:
			return "Default";
		case DisplayMode::kEnemies:
			return "Enemies";
		case DisplayMode::kAllies:
			return "Allies";
		case DisplayMode::kWalls:
			return "Walls";
		case DisplayMode::kStatusCells:
			return "Status cells";
		case DisplayMode::kAll:
			return "All";
	}
	return "";
}

std::string Renderer::key_label(const GameCommand command, const KeyBindings& key_bindings) const {
	return std::string("[") + key_bindings.get_key(command) + "]";
}

std::string Renderer::option_label(const size_t option_index, const KeyBindings& key_bindings) const {
	return key_label(option_commands_.get_command(option_index), key_bindings);
}

std::string Renderer::describe_robot(const bool is_player, const bool is_enemy, const int id) const {
	const std::string team = is_player ? "PLAYER" : (is_enemy ? "ENEMY" : "ALLY");
	return "[" + team + std::to_string(id) + "]";
}

char Renderer::get_cell_symbol(const Cell& cell) const {
	if (cell.has_robot()) {
		const Robot& robot = cell.get_robot();
		if (robot.is_player()) {
			return kPlayer;
		}
		return robot.is_enemy() ? kEnemy : kAlly;
	}
	if (!cell.is_passable()) {
		return kWallCell;
	}
	if (cell.is_arena()) {
		return kArena;
	}
	if (cell.get_move_cost() == 1) {
		return kEmptyCell;
	}
	return static_cast<char>('0' + cell.get_move_cost());
}

std::string Renderer::get_cell_color(const Cell& cell) const {
	if (cell.has_robot()) {
		const bool is_enemy = cell.get_robot().is_enemy();
		if (is_enemy && highlights(DisplayMode::kEnemies)) {
			return kColorRed;
		}
		if (!is_enemy && highlights(DisplayMode::kAllies)) {
			return kColorGreen;
		}
		return "";
	}
	if (!cell.is_passable() && highlights(DisplayMode::kWalls)) {
		return kColorYellow;
	}
	if (cell.has_statuses() && highlights(DisplayMode::kStatusCells)) {
		return kColorCyan;
	}
	return "";
}

Frame Renderer::render_field(const LevelController& level) const {
	Frame lines;
	const Field& field = level.get_field();
	const Robot& player = level.get_player();
	const int vision_radius = player.get_vision_radius();
	const CellPosition player_position = field.get_robot_position(player.get_id());
	const bool reveals_everything = level.is_finished() || !player.is_alive();
	const std::optional<CellPosition> cursor_position = level.get_cursor_position();

	for (int y = field.get_height() - 1; y >= 0; y--) {
		std::string row;
		for (int x = 0; x < field.get_width(); x++) {
			const CellPosition position{x, y};
			const Cell& cell = field.get_cell(position);
			char symbol;
			std::string color;

			if (!reveals_everything && !player_position.is_in_radius(position, vision_radius)) {
				symbol = (!cell.is_passable() && cell.is_discovered()) ? kWallCell : kInvisibleCell;
			} else {
				symbol = get_cell_symbol(cell);
				color = get_cell_color(cell);
			}

			const bool visible_status = symbol != kInvisibleCell && !cell.has_robot() && cell.has_statuses();
			customize(display_modes_[display_mode_index_], visible_status ? 'S' : symbol, symbol, color);
			const bool is_cursor = cursor_position.has_value() && *cursor_position == position;
			if (is_cursor) {
				row += kColorCursor;
			}
			row += color + symbol;
			if (is_cursor || !color.empty()) {
				row += kColorDefault;
			}
			row += ' ';
		}
		lines.push_back(row);
	}
	return lines;
}

void Renderer::add_error_lines(Frame& lines, const ActionsLog& actions_log) const {
	for (const ActionResult& log : actions_log) {
		switch (log.move_error) {
			case MoveError::kHitWall:
				lines.push_back("Can't go there: a wall or the edge of the field.");
				break;
			case MoveError::kNotEnoughSpeed:
				lines.push_back("Not enough speed points.");
				break;
			case MoveError::kSlowdownBlock:
				lines.push_back("Slowed down: you can only use abilities or skip the turn.");
				break;
			case MoveError::kInvalidInput:
				lines.push_back("This command can't be used now.");
				break;
			case MoveError::kNone:
				break;
		}

		switch (log.ability_error) {
			case AbilityError::kNoMp:
				lines.push_back("Not enough MP.");
				break;
			case AbilityError::kOutOfRange:
				lines.push_back("The target is out of range.");
				break;
			case AbilityError::kInvalidTarget:
				lines.push_back("Invalid target for this ability.");
				break;
			case AbilityError::kNeedToChoose:
				lines.push_back("Please choose a level-up option first.");
				break;
			case AbilityError::kNotUnlocked:
				lines.push_back("No such ability yet.");
				break;
			case AbilityError::kOverloaded:
				lines.push_back("Ability failed: the robot is overloaded.");
				break;
			case AbilityError::kNone:
				break;
		}
	}
}

void Renderer::add_action_lines(Frame& lines, const ActionsLog& actions_log) const {
	for (const ActionResult& log : actions_log) {
		if (!log.occurred) {
			continue;
		}

		const std::string source = describe_robot(log.source_is_player, log.source_is_enemy, log.source_id);
		const std::string target = describe_robot(log.target_is_player, log.target_is_enemy, log.target_id);

		if (log.is_attack) {
			lines.push_back(source + " dealt " + std::to_string(log.amount) + " DMG to " + target + "!");
			if (log.target_killed) {
				lines.push_back("It was deadly! " + target + " was killed!");
			}
			if (log.source_level_prev < log.source_level_new) {
				lines.push_back(source + " leveled up to LVL" + std::to_string(log.source_level_new) + "!");
			}
		} else if (log.source_id != -1) {
			lines.push_back(source + " healed " + std::to_string(log.amount) + " HP to " + target + "!");
		}

		if (log.victory) {
			lines.push_back("VICTORY!");
		} else if (log.defeat) {
			lines.push_back("DEFEAT!");
		}
	}
}

std::string Renderer::describe_level(const GameProgress& progress) const {
	std::string text = "LEVEL " + std::to_string(progress.get_level_number());
	if (progress.get_level_count().has_value()) {
		text += "/" + std::to_string(*progress.get_level_count());
	}
	if (!progress.get_level_name().empty()) {
		text += ": " + progress.get_level_name();
	}
	return text;
}

Frame Renderer::render_basic_ui(const LevelController& level, const GameProgress& progress) const {
	Frame lines;
	const Robot& player = level.get_player();

	lines.push_back(describe_level(progress));

	lines.push_back("SEED: " + std::to_string(level.get_seed()) + " | TURN: " +
		std::to_string(level.get_current_turn()));
	lines.push_back("ALLIES ALIVE: " + std::to_string(level.get_allies_alive()) +
		" | ENEMIES ALIVE: " + std::to_string(level.get_enemies_alive()));
	lines.push_back("");
	lines.push_back("LVL: " + std::to_string(player.get_level()));
	lines.push_back("HP: " + std::to_string(player.get_hp()) + "/" + std::to_string(player.get_max_hp()));
	lines.push_back("MP: " + std::to_string(player.get_mp()) + "/" + std::to_string(player.get_max_mp()));
	lines.push_back("DMG: " + std::to_string(player.get_dmg()));
	lines.push_back("SPEED POINTS: " + std::to_string(player.get_speed_points()));

	std::string statuses;
	if (player.get_shield() > 0) {
		statuses += "[SHIELD:" + std::to_string(player.get_shield()) + "] ";
	}
	if (player.get_slow_count() > 0) {
		statuses += "[SLOWDOWN:" + std::to_string(player.get_slow_count()) + "] ";
	}
	if (player.get_burning_count() > 0) {
		statuses += "[BURNING:" + std::to_string(player.get_burning_count()) + "] ";
	}
	if (player.has_status(StatusType::kOverload)) {
		statuses += "[OVERLOAD] ";
	}
	if (!statuses.empty()) {
		lines.push_back("STATUSES: " + statuses);
	}

	lines.push_back("");
	if (!level.is_finished()) {
		lines.push_back(level.is_player_turn() ? "Your turn." : "Robots are moving...");
	}
	add_error_lines(lines, level.get_actions_log());
	add_action_lines(lines, level.get_actions_log());
	return lines;
}

Frame Renderer::render_ability_ui(const LevelController& level, const KeyBindings& key_bindings) const {
	Frame lines;
	const Robot& player = level.get_player();
	const PlayerInputMode mode = level.get_player_input_mode();

	lines.push_back("ABILITIES:");
	if (player.get_ability_count() == 0) {
		lines.push_back("None yet.");
	}

	for (size_t i = 0; i < player.get_ability_count(); i++) {
		const Ability* ability = player.get_ability(i);
		std::string row = option_label(i, key_bindings) + " " + ability->get_name() +
			" MP: " + std::to_string(ability->get_mp_cost());

		const bool is_highlighted = mode == PlayerInputMode::kAbilityMenu ||
			(mode == PlayerInputMode::kAbilityTargeting && i == level.get_selected_ability_index());
		lines.push_back(is_highlighted ? kColorYellow + row + kColorDefault : row);
	}

	if (mode == PlayerInputMode::kLevelUpChoice && !level.is_finished()) {
		lines.push_back("");
		lines.push_back("Level up! Choose:");
		const LevelUpOptions options(player);
		for (size_t i = 0; i < options.get_option_count(); i++) {
			const LevelUpOptions::Option& option = options.get_option(i);
			lines.push_back(option_label(i, key_bindings) +
				(option.kind == LevelUpOptions::Kind::kLearnNew ? " NEW: " : " UPGRADE: ") +
				option.ability_name);
		}
	}
	return lines;
}

Frame Renderer::render_controls_ui(const LevelController& level, const GameProgress& progress,
		const KeyBindings& key_bindings) const {
	Frame lines;
	lines.push_back("CONTROLS:");
	lines.push_back(key_label(GameCommand::kMoveUp, key_bindings) + key_label(GameCommand::kMoveLeft, key_bindings) +
		key_label(GameCommand::kMoveDown, key_bindings) + key_label(GameCommand::kMoveRight, key_bindings) +
		" - Move");
	lines.push_back(key_label(GameCommand::kSkipTurn, key_bindings) + " - Skip the turn");
	lines.push_back(key_label(GameCommand::kOpenAbilityMenu, key_bindings) + " - Abilities");
	lines.push_back(key_label(GameCommand::kCycleDisplayMode, key_bindings) + " - Display mode: " +
		get_display_mode_name());
	if (!level.is_finished()) {
		lines.push_back(key_label(GameCommand::kSaveGame, key_bindings) + " - Save");
	}
	if (progress.get_state() == GameState::kPlaying || progress.get_state() == GameState::kLevelCompleted) {
		lines.push_back(key_label(GameCommand::kLoadGame, key_bindings) + " - Load");
		lines.push_back(key_label(GameCommand::kExitToMenu, key_bindings) + " - Menu (no autosave)");
	}

	lines.push_back("");
	if (progress.get_state() == GameState::kLevelCompleted) {
		lines.push_back("LEVEL COMPLETE! " + key_label(GameCommand::kConfirm, key_bindings) + " - next level.");
		return lines;
	}
	if (progress.get_state() == GameState::kWon) {
		lines.push_back("VICTORY!");
		return lines;
	}
	if (level.is_finished()) {
		return lines;
	}

	switch (level.get_player_input_mode()) {
		case PlayerInputMode::kAbilityMenu:
			lines.push_back("Choose an ability, " + key_label(GameCommand::kCancel, key_bindings) + " - cancel.");
			break;
		case PlayerInputMode::kAbilityTargeting:
			lines.push_back("Move the cursor, " + key_label(GameCommand::kConfirm, key_bindings) +
				" - confirm, " + key_label(GameCommand::kCancel, key_bindings) + " - cancel.");
			break;
		case PlayerInputMode::kLevelUpChoice:
			lines.push_back("Choose a level-up option.");
			break;
		case PlayerInputMode::kFreeMove:
			break;
	}
	return lines;
}

void Renderer::render_all(const std::vector<Frame>& frames) const {
	size_t max_height = 0;
	for (const Frame& frame : frames) {
		max_height = std::max(max_height, frame.size());
	}

	std::vector<size_t> widths;
	for (const Frame& frame : frames) {
		size_t width = 0;
		for (const std::string& line : frame) {
			width = std::max(width, visible_len(line));
		}
		widths.push_back(width);
	}

	for (size_t row = 0; row < max_height; row++) {
		std::string output;
		for (size_t i = 0; i < frames.size(); i++) {
			const std::string line = row < frames[i].size() ? frames[i][row] : "";
			output += line;
			if (i + 1 < frames.size()) {
				output += std::string(widths[i] - visible_len(line), ' ') + kMergeOffset;
			}
		}
		std::cout << output << std::endl;
	}
}

void Renderer::render(const LevelController& level, const GameProgress& progress,
		const KeyBindings& key_bindings) const {
	std::cout << kClearScreen;
	render_all({
		render_field(level),
		render_basic_ui(level, progress),
		render_ability_ui(level, key_bindings),
		render_controls_ui(level, progress, key_bindings)
	});
}

void Renderer::render_modes(const KeyBindings& keys) const {
	std::cout << kClearScreen;
	const auto unit = kRandomLevelCount == 1 ? "level" : "levels";
	render_all({{"CHOOSE MODE", "",
		option_label(0, keys) + " Levels (" + kLevelsDirectoryPath + "/*" + kLevelFileExtension + ")",
		option_label(1, keys) + " " + kRandomModeName + " (" + std::to_string(kRandomLevelCount) + " " + unit + ")",
		option_label(2, keys) + " " + kInfiniteModeName,
		option_label(3, keys) + " Exit"}});
}

void Renderer::render_main_menu(const KeyBindings& key_bindings, const std::string& mode) const {
	std::cout << kClearScreen;
	render_all({{
		std::string("A GAME ABOUT ROBOTS KILLING EACH OTHER WOAH COOL!") + (mode.empty() ? "" : " MODE: " + mode),
		"",
		option_label(0, key_bindings) + " New game",
		option_label(1, key_bindings) + " Load game",
		option_label(2, key_bindings) + (mode.empty() ? " Exit" : " Change mode")
	}});
}

void Renderer::render_notice(const std::vector<std::string>& lines) const {
	render_all({lines});
}
