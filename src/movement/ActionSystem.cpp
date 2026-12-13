#include "ActionSystem.hpp"

#include "../common/CellPosition.hpp"
#include "../common/constants.hpp"
#include "../entities/Robot.hpp"
#include "../field/Cell.hpp"
#include "../field/Field.hpp"

void ActionSystem::update_player_vision(Field &field, const Robot &player) {
	if (!player.is_alive()) {
		return;
	}
	int vision_rad = player.get_vision_radius();
	CellPosition robot_pos = field.get_robot_position(player.get_id());
	for (int x = robot_pos.x - vision_rad; x <= robot_pos.x + vision_rad; x++) {
		for (int y = robot_pos.y - vision_rad; y <= robot_pos.y + vision_rad; y++) {
			CellPosition position {x, y};
			if (!field.is_valid_position(position) ||
				!robot_pos.is_in_radius(position, vision_rad)) {
				continue;
			}
			if (!field.get_cell(position).is_passable()) {
					field.discover_cell(position);
			}
		}
	}
}

MoveResult ActionSystem::check_step(const Field& field, const Robot& robot, const char direction) const {
	MoveResult result;
	CellPosition next_pos = field.get_robot_position(robot.get_id()).shifted_pos(direction);

	if (!field.is_valid_position(next_pos) || !field.get_cell(next_pos).is_passable()) {
		result.error = MoveError::kHitWall;
		return result;
	}

	const bool is_interaction = field.get_cell(next_pos).has_robot();
	if (!is_interaction && robot.get_speed_points() <= 0) {
		result.error = MoveError::kNotEnoughSpeed;
	}
	return result;
}

void ActionSystem::move_robot(Field &field, Robot &robot, const char move_direction) {
	int robot_id = robot.get_id();
	CellPosition robot_pos = field.get_robot_position(robot_id);
	CellPosition target_pos = robot_pos.shifted_pos(move_direction);
	Cell& target_cell = field.get_cell(target_pos);

	if (target_cell.has_robot()) {
		Robot& target_robot = target_cell.get_robot();
		ActionResult new_action = robot.interact(target_robot);
		actions_log_.push_back(new_action);

		if (new_action.target_killed) {
			field.remove_robot_from_field(target_robot.get_id());
		}
	}
	else {
		robot.reduce_speed_points(target_cell.get_move_cost());
		field.update_robot_position(robot, target_pos);
	}
}

const ActionsLog& ActionSystem::get_actions_log() const {
	return actions_log_;
}

void ActionSystem::add_action(const ActionResult &action) {
	actions_log_.push_back(action);
}

void ActionSystem::clear_log() {
	actions_log_.clear();
}

void ActionSystem::report_move_error(const MoveError error) {
	ActionResult log;
	log.move_error = error;
	actions_log_.push_back(log);
}

AbilityError ActionSystem::report_ability_error(const AbilityError error) {
	ActionResult log;
	log.occurred = true;
	log.ability_error = error;
	actions_log_.push_back(log);
	return error;
}

AbilityError ActionSystem::use_ability(Field& field, Robot& robot, const Ability& ability,
		const int target_x, const int target_y) {
	if (robot.get_mp() < ability.get_mp_cost()) {
		return report_ability_error(AbilityError::kNoMp);
	}

	if (robot.has_status(StatusType::kOverload)) {
		robot.remove_status(StatusType::kOverload);
		return report_ability_error(AbilityError::kOverloaded);
	}

	CellPosition pos = field.get_robot_position(robot.get_id());
	AbilityResult res = ability.apply(robot, field, pos.x, pos.y,
		target_x, target_y);

	if (!res.is_valid()) {
		return report_ability_error(res.error);
	}

	robot.reduce_mp(ability.get_mp_cost());

	for (const AbilityHit& hit : res.hits) {
		ActionResult log;
		log.occurred = true;
		log.source_id = robot.get_id();
		log.source_is_enemy = robot.is_enemy();
		log.source_is_player = robot.is_player();
		log.target_is_enemy = hit.target_enemy;
		log.target_is_player = hit.target_player;
		log.is_attack = hit.is_attack;
		log.target_id = hit.target_id;
		log.amount = hit.amount;
		log.target_killed = hit.target_killed;
		actions_log_.push_back(log);
	}
	return AbilityError::kNone;
}
