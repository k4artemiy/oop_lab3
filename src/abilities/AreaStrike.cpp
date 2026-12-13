#include "../entities/Robot.hpp"
#include "../field/Field.hpp"
#include "AreaStrike.hpp"
#include "../status effects/Overload.hpp"

std::string AreaStrike::get_name() const {
	return "Area Strike";
}

int AreaStrike::get_mp_cost() const {
	return mp_cost_;
}

void AreaStrike::upgrade() {
	upgrade_count_++;
	radius_ += kAreaRadFactor;
}

AbilityResult AreaStrike::apply(Robot &robot, Field &field, int robot_x, int robot_y,
	int target_x, int target_y) const {
	AbilityResult result;
	CellPosition robot_pos{robot_x, robot_y};

	for (int dy = -radius_; dy <= radius_; dy++) {
		for (int dx = -radius_; dx <= radius_; dx++) {
			if (dx == 0 && dy == 0) continue;

			CellPosition target_pos{robot_x + dx, robot_y + dy};
			if (!robot_pos.is_in_radius(target_pos, radius_)) {
				continue;
			}
			if (field.is_valid_position(target_pos)) {
				Cell& cell = field.get_cell(target_pos);
				if (cell.has_robot()) {
					Robot& target = cell.get_robot();
					if (robot.is_enemy() != target.is_enemy()) {
						target.take_damage(damage_);

						AbilityHit hit;
						hit.target_id = target.get_id();
						hit.amount = damage_;
						hit.target_enemy = target.is_enemy();
						hit.target_player = target.is_player();
						hit.is_attack = true;
						hit.target_killed = !target.is_alive();

						result.hits.push_back(hit);

						if (target.is_alive()) {
							target.add_status(std::make_unique<Overload>());
						} else {
							field.remove_robot_from_field(target.get_id());
							robot.add_xp(kXpForKilling);
						}
					}
				}
			}
		}
	}
	return result;
}
