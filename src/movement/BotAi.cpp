#include "BotAi.hpp"
#include "../common/CellPosition.hpp"
#include "../entities/Robot.hpp"
#include "../field/Field.hpp"
#include "../field/Cell.hpp"
#include "../abilities/Ability.hpp"

#include <algorithm>
#include <cmath>
#include <random>

int BotAi::get_distance(CellPosition a, CellPosition b) const {
	return std::max(std::abs(a.x - b.x), std::abs(a.y - b.y));
}

CellPosition BotAi::find_target(Field &field, Robot &bot) const {
	CellPosition bot_pos = field.get_robot_position(bot.get_id());
	int vision = bot.get_vision_radius();

	CellPosition closest_enemy = {-1, -1};
	int min_enemy_dist = 999999;
	CellPosition closest_injured_ally = {-1, -1};
	int min_injured_ally_dist = 999999;

	for (int x = bot_pos.x - vision; x <= bot_pos.x + vision; x++) {
		for (int y = bot_pos.y - vision; y <= bot_pos.y + vision; y++) {
			int dx = x - bot_pos.x;
			int dy = y - bot_pos.y;
			int dist_square = dx * dx + dy * dy;
			CellPosition target_pos = {x, y};

			if (!bot_pos.is_in_radius(target_pos, vision)) {
				continue;
			}

			if (field.is_valid_position(target_pos) && target_pos != bot_pos) {
				const Cell& cell = field.get_cell(target_pos);

				if (!cell.is_passable()) {
					continue;
				}

				if (cell.has_robot()) {
					Robot& target = cell.get_robot();
					bool is_same_team = (target.is_enemy() == bot.is_enemy());

					if (!is_same_team) {
						if (dist_square < min_enemy_dist) {
							min_enemy_dist = dist_square;
							closest_enemy = target_pos;
						}
					}

					else if (target.get_hp() < target.get_max_hp()) {
						if (dist_square < min_injured_ally_dist) {
							min_injured_ally_dist = dist_square;
							closest_injured_ally = target_pos;
						}
					}
				}
			}
		}
	}

	if (field.is_valid_position(closest_enemy)) {
		return closest_enemy;
	}

	if (field.is_valid_position(closest_injured_ally)) {
		return closest_injured_ally;
	}

	return field.get_arena_position();
}

std::vector<char> BotAi::build_path(Field &field, Robot &bot, CellPosition target_pos) const {
	std::vector<char> path;
	int speed_points = bot.get_speed_points();
	CellPosition cur_pos = field.get_robot_position(bot.get_id());

	const std::vector directions = {kMoveUp, kMoveDown, kMoveLeft, kMoveRight};

	while (speed_points > 0) {
		int min_distance_to_target = 999999;
		char best_direction = kSkip;

		for (char direction : directions) {
			CellPosition next_pos = cur_pos.shifted_pos(direction);

			if (!field.is_valid_position(next_pos)) {
				continue;
			}

			const Cell& next_cell = field.get_cell(next_pos);

			if (!next_cell.is_passable() || (next_cell.has_robot() &&
				(next_pos != target_pos))) {
				continue;
			}

			int distance_to_target = get_distance(next_pos, target_pos);

			if (distance_to_target < min_distance_to_target) {
				min_distance_to_target = distance_to_target;
				best_direction = direction;
			}
		}

		if (best_direction == kSkip) {
			path.push_back(best_direction);
			break;
		}

		CellPosition best_next_pos = cur_pos.shifted_pos(best_direction);

		if (best_next_pos == target_pos) {
			path.push_back(best_direction);
			return path;
		}

		path.push_back(best_direction);
		speed_points -= field.get_cell(best_next_pos).get_move_cost();
		cur_pos = best_next_pos;
	}

	return path;
}

std::vector<char> BotAi::generate_path(Field &field, Robot &bot) const {
	CellPosition target_pos = find_target(field, bot);

	if (field.is_valid_position(target_pos)) {
		return build_path(field, bot, target_pos);
	}

	return {kSkip};
}

BotAbilityAction BotAi::execute_abil(Field &field, Robot &bot) const {
	BotAbilityAction action;

	if (!bot.is_alive()) {
		return action;
	}

	const int n = static_cast<int>(bot.get_ability_count());
	if (n == 0) {
		return action;
	}

	CellPosition bot_pos = field.get_robot_position(bot.get_id());
	CellPosition target_pos = find_target(field, bot);
	int dist_to_target = get_distance(bot_pos, target_pos);

	for (int i = 0; i < n; i++) {
		const Ability* ability = bot.get_ability(static_cast<size_t>(i));
		if (ability == nullptr) {
			continue;
		}
		if (bot.get_mp() < ability->get_mp_cost()) {
			continue;
		}
		if (ability->get_type() == AbilityId::kSelfHeal) {
			if (bot.get_hp() * 2 < bot.get_max_hp()) {
				action.choice = i + 1;
				return action;
			}
		}
		else if (ability->get_type() == AbilityId::kTeleport) {
			if (dist_to_target <= 1) {
				continue;
			}

			CellPosition best_pos = bot_pos;
			int best_dist = dist_to_target;
			const int rad = kTeleportRad;

			for (int dx = -rad; dx <= rad; dx++) {
				for (int dy = -rad; dy <= rad; dy++) {
					if (dx == 0 && dy == 0) {
						continue;
					}
					CellPosition cand{bot_pos.x + dx, bot_pos.y + dy};
					if (!field.is_valid_position(cand)) {
						continue;
					}
					if (!bot_pos.is_in_radius(cand, rad)) {
						continue;
					}
					const Cell& cell = field.get_cell(cand);
					if (!cell.is_passable() || cell.has_robot()) {
						continue;
					}
					int d = get_distance(cand, target_pos);
					if (d < best_dist) {
						best_dist = d;
						best_pos = cand;
					}
				}
			}
			if (best_pos != bot_pos) {
				action.choice = i + 1;
				action.target_x = best_pos.x;
				action.target_y = best_pos.y;
				return action;
			}
		}
	}
	return action;
}
