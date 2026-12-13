#include "PlayerController.hpp"
#include <stdexcept>

#include "../abilities/LevelUpOptions.hpp"
#include "../common/constants.hpp"

PlayerController::PlayerController(Field& field, Robot& player, ActionSystem& action_system)
	: field_(field),
	player_(player),
	action_system_(action_system)
{}

void PlayerController::restore_input(const LevelTurnState& state) {
	if ((state.ability_menu_open || state.cursor) &&
			(player_.has_pending_abil() || player_.get_ability_count() == 0)) {
		throw std::invalid_argument("Cannot open the saved ability menu.");
	}
	if (state.cursor) {
		const Ability* ability = player_.get_ability(state.ability_index);
		if (state.ability_menu_open || !field_.is_valid_position(*state.cursor) ||
				!ability || !ability->needs_target() || player_.get_mp() < ability->get_mp_cost()) {
			throw std::invalid_argument("Invalid saved ability or cursor.");
		}
		selected_ability_index_ = state.ability_index;
		cursor_position_ = *state.cursor;
		mode_ = PlayerInputMode::kAbilityTargeting;
	} else {
		mode_ = state.ability_menu_open ? PlayerInputMode::kAbilityMenu : PlayerInputMode::kFreeMove;
	}
}

void PlayerController::begin_turn() {
	is_movement_blocked_ = player_.has_status(StatusType::kSlowdown);
	mode_ = PlayerInputMode::kFreeMove;
}

PlayerInputMode PlayerController::get_mode() const {
	if (player_.has_pending_abil()) {
		return PlayerInputMode::kLevelUpChoice;
	}
	return mode_;
}

std::optional<CellPosition> PlayerController::get_cursor_position() const {
	if (mode_ == PlayerInputMode::kAbilityTargeting) {
		return cursor_position_;
	}
	return std::nullopt;
}

size_t PlayerController::get_selected_ability_index() const {
	return selected_ability_index_;
}

bool PlayerController::is_movement_blocked() const {
	return is_movement_blocked_;
}

void PlayerController::set_movement_blocked(const bool is_blocked) {
	is_movement_blocked_ = is_blocked;
}

char PlayerController::find_direction(const GameCommand command) const {
	switch (command) {
		case GameCommand::kMoveUp:
			return kMoveUp;
		case GameCommand::kMoveDown:
			return kMoveDown;
		case GameCommand::kMoveLeft:
			return kMoveLeft;
		case GameCommand::kMoveRight:
			return kMoveRight;
		default:
			return '\0';
	}
}

bool PlayerController::handle_command(const GameCommand command) {
	action_system_.clear_log();

	switch (get_mode()) {
		case PlayerInputMode::kLevelUpChoice:
			handle_level_up_choice(command);
			return false;
		case PlayerInputMode::kAbilityMenu:
			handle_ability_menu(command);
			return false;
		case PlayerInputMode::kAbilityTargeting:
			handle_targeting(command);
			return false;
		case PlayerInputMode::kFreeMove:
			return handle_free_move(command);
	}
	return false;
}

bool PlayerController::handle_free_move(const GameCommand command) {
	if (command == GameCommand::kSkipTurn) {
		return true;
	}
	if (command == GameCommand::kOpenAbilityMenu) {
		open_ability_menu();
		return false;
	}

	const char direction = find_direction(command);
	if (direction == '\0') {
		action_system_.report_move_error(MoveError::kInvalidInput);
		return false;
	}
	return take_step(direction);
}

bool PlayerController::take_step(const char direction) {
	if (is_movement_blocked_) {
		action_system_.report_move_error(MoveError::kSlowdownBlock);
		return false;
	}

	const MoveResult check = action_system_.check_step(field_, player_, direction);
	if (!check.is_valid()) {
		action_system_.report_move_error(check.error);
		return false;
	}

	const CellPosition target_position = field_.get_robot_position(player_.get_id()).shifted_pos(direction);
	const bool is_interaction = field_.get_cell(target_position).has_robot();
	action_system_.move_robot(field_, player_, direction);

	return is_interaction || player_.get_speed_points() <= 0;
}

void PlayerController::open_ability_menu() {
	if (player_.get_ability_count() == 0) {
		action_system_.report_ability_error(AbilityError::kNotUnlocked);
		return;
	}
	mode_ = PlayerInputMode::kAbilityMenu;
}

void PlayerController::handle_ability_menu(const GameCommand command) {
	if (command == GameCommand::kCancel) {
		mode_ = PlayerInputMode::kFreeMove;
		return;
	}

	const std::optional<size_t> option_index = option_commands_.find_option_index(command);
	if (!option_index.has_value()) {
		action_system_.report_move_error(MoveError::kInvalidInput);
		return;
	}
	select_ability(*option_index);
}

void PlayerController::select_ability(const size_t ability_index) {
	const Ability* ability = player_.get_ability(ability_index);
	if (ability == nullptr) {
		action_system_.report_ability_error(AbilityError::kNotUnlocked);
		return;
	}

	selected_ability_index_ = ability_index;
	const CellPosition player_position = field_.get_robot_position(player_.get_id());

	if (!ability->needs_target()) {
		use_selected_ability_on(player_position);
		return;
	}

	if (player_.get_mp() < ability->get_mp_cost()) {
		action_system_.report_ability_error(AbilityError::kNoMp);
		return;
	}
	cursor_position_ = player_position;
	mode_ = PlayerInputMode::kAbilityTargeting;
}

void PlayerController::use_selected_ability_on(const CellPosition target_position) {
	const Ability* ability = player_.get_ability(selected_ability_index_);
	if (ability == nullptr) {
		mode_ = PlayerInputMode::kFreeMove;
		return;
	}

	const AbilityError error = action_system_.use_ability(field_, player_, *ability,
		target_position.x, target_position.y);
	if (error == AbilityError::kNone) {
		mode_ = PlayerInputMode::kFreeMove;
	}
}

void PlayerController::handle_targeting(const GameCommand command) {
	if (command == GameCommand::kCancel) {
		mode_ = PlayerInputMode::kFreeMove;
		return;
	}
	if (command == GameCommand::kConfirm) {
		use_selected_ability_on(cursor_position_);
		return;
	}

	const char direction = find_direction(command);
	if (direction == '\0') {
		action_system_.report_move_error(MoveError::kInvalidInput);
		return;
	}
	move_cursor(direction);
}

void PlayerController::move_cursor(const char direction) {
	const CellPosition next_position = cursor_position_.shifted_pos(direction);
	if (field_.is_valid_position(next_position)) {
		cursor_position_ = next_position;
	}
}

void PlayerController::handle_level_up_choice(const GameCommand command) {
	const std::optional<size_t> option_index = option_commands_.find_option_index(command);
	if (!option_index.has_value() || *option_index >= LevelUpOptions(player_).get_option_count()) {
		action_system_.report_ability_error(AbilityError::kNeedToChoose);
		return;
	}
	apply_level_up_option(*option_index);
}

void PlayerController::apply_level_up_option(const size_t option_index) {
	const LevelUpOptions options(player_);
	const LevelUpOptions::Option& option = options.get_option(option_index);

	if (option.kind == LevelUpOptions::Kind::kLearnNew) {
		player_.add_ability(ability_factory_.create(option.ability_id));
	} else {
		player_.upgrade_ability(option.ability_index);
	}
	player_.clear_pending_abil();
}
