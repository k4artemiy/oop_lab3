#pragma once

#include <optional>
#include <vector>
#include "../common/CellPosition.hpp"
#include "../entities/Robot.hpp"
#include "../field/Field.hpp"
#include "../input/GameCommand.hpp"
#include "../movement/ActionSystem.hpp"
#include "BotsController.hpp"
#include "LevelOutcome.hpp"
#include "LevelTurnState.hpp"
#include "PlayerController.hpp"
#include "PlayerInputMode.hpp"
#include "TurnPhase.hpp"

class LevelController {
private:
	Field& field_;
	std::vector<Robot*>& allies_;
	std::vector<Robot*>& enemies_;
	Robot& player_;
	unsigned seed_;

	ActionSystem action_system_;
	PlayerController player_controller_;
	BotsController bots_controller_;

	int current_turn_ = 1;
	TurnPhase phase_ = TurnPhase::kPlayerTurn;
	LevelOutcome outcome_ = LevelOutcome::kInProgress;
	std::vector<Robot*> bots_of_turn_;
	size_t next_bot_index_ = 0;

	int count_alive(const std::vector<Robot*>& robots) const;
	void update_outcome();
	void begin_bots_phase();
	void finish_turn();
	void refresh_robots(const std::vector<Robot*>& robots);

public:
	LevelController(Field& field, std::vector<Robot*>& allies, std::vector<Robot*>& enemies,
		Robot& player, unsigned seed);

	LevelController(const LevelController&) = delete;
	LevelController& operator=(const LevelController&) = delete;

	void handle_player_command(GameCommand command);
	void advance_bots();

	LevelTurnState get_turn_state() const;
	void restore_turn_state(const LevelTurnState& turn_state);

	bool is_player_turn() const;
	bool is_finished() const;
	LevelOutcome get_outcome() const;

	const Field& get_field() const;
	const Robot& get_player() const;
	int get_current_turn() const;
	unsigned get_seed() const;
	int get_allies_alive() const;
	int get_enemies_alive() const;
	const ActionsLog& get_actions_log() const;

	PlayerInputMode get_player_input_mode() const;
	std::optional<CellPosition> get_cursor_position() const;
	size_t get_selected_ability_index() const;
};
