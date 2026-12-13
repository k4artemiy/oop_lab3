#pragma once
#include "../field/Field.hpp"
#include "ActionResult.hpp"
#include "MoveResult.hpp"

#include <vector>
#include "../abilities/Ability.hpp"

using ActionsLog = std::vector<ActionResult>;

class Robot;

class ActionSystem {
private:
	ActionsLog actions_log_;

public:
	ActionSystem() = default;

	MoveResult check_step(const Field& field, const Robot& robot, char direction) const;
	void move_robot(Field& field, Robot& robot, char move_direction);

	const ActionsLog& get_actions_log() const;
	void add_action(const ActionResult& action);
	void clear_log();
	void report_move_error(MoveError error);
	AbilityError report_ability_error(AbilityError error);

	void update_player_vision(Field& field, const Robot& player);

	AbilityError use_ability(Field& field, Robot& robot, const Ability& ability,
		int target_x, int target_y);
};
