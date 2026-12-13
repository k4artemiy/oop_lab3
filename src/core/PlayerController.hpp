#pragma once
#include "LevelTurnState.hpp"

#include <optional>
#include "../abilities/AbilityFactory.hpp"
#include "../common/CellPosition.hpp"
#include "../entities/Robot.hpp"
#include "../field/Field.hpp"
#include "../input/GameCommand.hpp"
#include "../input/OptionCommands.hpp"
#include "../movement/ActionSystem.hpp"
#include "PlayerInputMode.hpp"

class PlayerController {
private:
	Field& field_;
	Robot& player_;
	ActionSystem& action_system_;
	AbilityFactory ability_factory_;
	OptionCommands option_commands_;

	PlayerInputMode mode_ = PlayerInputMode::kFreeMove;
	bool is_movement_blocked_ = false;
	size_t selected_ability_index_ = 0;
	CellPosition cursor_position_ = {0, 0};

	char find_direction(GameCommand command) const;

	bool handle_free_move(GameCommand command);
	bool take_step(char direction);
	void open_ability_menu();

	void handle_ability_menu(GameCommand command);
	void select_ability(size_t ability_index);
	void use_selected_ability_on(CellPosition target_position);

	void handle_targeting(GameCommand command);
	void move_cursor(char direction);

	void handle_level_up_choice(GameCommand command);
	void apply_level_up_option(size_t option_index);

public:
	PlayerController(Field& field, Robot& player, ActionSystem& action_system);

	void begin_turn();
	void restore_input(const LevelTurnState& state);

	bool handle_command(GameCommand command);

	PlayerInputMode get_mode() const;
	std::optional<CellPosition> get_cursor_position() const;
	bool is_movement_blocked() const;
	void set_movement_blocked(bool is_blocked);
	size_t get_selected_ability_index() const;
};
