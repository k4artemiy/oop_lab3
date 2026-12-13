#include "RangedAttack.hpp"
#include "../common/CellPosition.hpp"
#include "../entities/Robot.hpp"
#include "../field/Field.hpp"
#include "../status effects/Burning.hpp"

std::string RangedAttack::get_name() const {
	return "Ranged Attack";
}

int RangedAttack::get_mp_cost() const {
	return mp_cost_;
}

void RangedAttack::upgrade() {
	upgrade_count_++;
	damage_ += kRangedDmgFactor;
}

AbilityResult RangedAttack::apply(Robot& robot, Field& field, int robot_x, int robot_y,
	int target_x, int target_y) const {
	CellPosition robot_pos{robot_x, robot_y};
	CellPosition target_pos{target_x, target_y};

	if (!robot_pos.is_in_radius(target_pos, radius_) ||
		!field.is_valid_position(target_pos)) {
		return AbilityResult{AbilityError::kOutOfRange};
	}

	Cell& cell = field.get_cell(target_pos);
	if (!cell.has_robot()) {
		return AbilityResult{AbilityError::kInvalidTarget};
	}

	Robot& target = cell.get_robot();
	if (target.get_id() == robot.get_id()) {
		return AbilityResult{AbilityError::kInvalidTarget};
	}
	if (robot.is_enemy() != target.is_enemy()) {
		target.take_damage(damage_);

		AbilityResult result;
		AbilityHit hit;
		hit.target_id = target.get_id();
		hit.amount = damage_;
		hit.is_attack = true;
		hit.target_enemy = target.is_enemy();
		hit.target_player = target.is_player();
		hit.target_killed = !target.is_alive();
		result.hits.push_back(hit);

		if (target.is_alive()) {
			target.add_status(std::make_unique<Burning>());
		} else {
			field.remove_robot_from_field(target.get_id());
			robot.add_xp(kXpForKilling);
		}

		return result;
	}

	return AbilityResult{AbilityError::kInvalidTarget};
}
