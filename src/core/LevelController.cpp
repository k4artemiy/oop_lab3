#include "LevelController.hpp"

#include <stdexcept>

LevelController::LevelController(Field& field, std::vector<Robot*>& allies, std::vector<Robot*>& enemies,
		Robot& player, const unsigned seed)
	: field_(field),
	allies_(allies),
	enemies_(enemies),
	player_(player),
	seed_(seed),
	player_controller_(field, player, action_system_),
	bots_controller_(field, action_system_)
{
	action_system_.update_player_vision(field_, player_);
	player_controller_.begin_turn();
	update_outcome();
}

void LevelController::handle_player_command(const GameCommand command) {
	if (is_finished() || phase_ != TurnPhase::kPlayerTurn) {
		return;
	}

	const bool is_turn_over = player_controller_.handle_command(command);
	action_system_.update_player_vision(field_, player_);

	update_outcome();
	if (!is_finished() && is_turn_over) {
		begin_bots_phase();
	}
}

void LevelController::begin_bots_phase() {
	phase_ = TurnPhase::kBotsTurn;
	bots_of_turn_.clear();
	for (Robot* ally : allies_) {
		if (ally != &player_) {
			bots_of_turn_.push_back(ally);
		}
	}
	bots_of_turn_.insert(bots_of_turn_.end(), enemies_.begin(), enemies_.end());
	next_bot_index_ = 0;
}

void LevelController::advance_bots() {
	if (is_finished() || phase_ != TurnPhase::kBotsTurn) {
		return;
	}

	while (next_bot_index_ < bots_of_turn_.size()) {
		Robot& bot = *bots_of_turn_[next_bot_index_];
		next_bot_index_++;
		if (bots_controller_.can_act(bot)) {
			bots_controller_.execute_turn(bot);
			update_outcome();
			return;
		}
	}
	finish_turn();
}

void LevelController::finish_turn() {
	refresh_robots(enemies_);
	refresh_robots(allies_);
	current_turn_++;

	update_outcome();
	if (is_finished()) {
		return;
	}

	action_system_.clear_log();
	phase_ = TurnPhase::kPlayerTurn;
	player_controller_.begin_turn();
}

void LevelController::refresh_robots(const std::vector<Robot*>& robots) {
	for (Robot* robot : robots) {
		if (!robot->is_alive()) {
			continue;
		}

		robot->tick_statuses();
		if (!robot->is_alive()) {
			field_.remove_robot_from_field(robot->get_id());
			continue;
		}

		robot->restore_mp();
		robot->restore_speed_points();
	}
}

void LevelController::update_outcome() {
	if (is_finished()) {
		return;
	}

	ActionResult result;
	if (!player_.is_alive()) {
		outcome_ = LevelOutcome::kDefeat;
		result.defeat = true;
	} else if (count_alive(enemies_) == 0) {
		outcome_ = LevelOutcome::kVictory;
		result.victory = true;
	} else {
		return;
	}

	result.occurred = true;
	action_system_.add_action(result);
}

int LevelController::count_alive(const std::vector<Robot*>& robots) const {
	int alive_count = 0;
	for (const Robot* robot : robots) {
		if (robot->is_alive()) {
			alive_count++;
		}
	}
	return alive_count;
}

LevelTurnState LevelController::get_turn_state() const {
	return {current_turn_, player_controller_.is_movement_blocked(),
		get_player_input_mode() == PlayerInputMode::kAbilityMenu, get_cursor_position(),
		get_cursor_position() ? get_selected_ability_index() : 0};
}

void LevelController::restore_turn_state(const LevelTurnState& turn_state) {
	if (turn_state.current_turn < 1) {
		throw std::invalid_argument("Error: The turn number must be positive.");
	}
	player_controller_.restore_input(turn_state);
	current_turn_ = turn_state.current_turn;
	player_controller_.set_movement_blocked(turn_state.is_player_movement_blocked);
}

bool LevelController::is_player_turn() const {
	return phase_ == TurnPhase::kPlayerTurn;
}

bool LevelController::is_finished() const {
	return outcome_ != LevelOutcome::kInProgress;
}

LevelOutcome LevelController::get_outcome() const {
	return outcome_;
}

const Field& LevelController::get_field() const {
	return field_;
}

const Robot& LevelController::get_player() const {
	return player_;
}

int LevelController::get_current_turn() const {
	return current_turn_;
}

unsigned LevelController::get_seed() const {
	return seed_;
}

int LevelController::get_allies_alive() const {
	return count_alive(allies_);
}

int LevelController::get_enemies_alive() const {
	return count_alive(enemies_);
}

const ActionsLog& LevelController::get_actions_log() const {
	return action_system_.get_actions_log();
}

PlayerInputMode LevelController::get_player_input_mode() const {
	return player_controller_.get_mode();
}

std::optional<CellPosition> LevelController::get_cursor_position() const {
	return player_controller_.get_cursor_position();
}

size_t LevelController::get_selected_ability_index() const {
	return player_controller_.get_selected_ability_index();
}
