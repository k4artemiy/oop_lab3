#include "Teleport.hpp"
#include "../field/Field.hpp"

std::string Teleport::get_name() const {
	return "Teleport";
}

int Teleport::get_mp_cost() const {
	return mp_cost_;
}

void Teleport::upgrade() {
	upgrade_count_++;
	mp_cost_ = std::max(mp_cost_ - kTeleportCostFactor, kTeleportCostMin);
}

AbilityResult Teleport::apply(Robot &robot, Field &field, int robot_x, int robot_y,
	int target_x, int target_y) const {
	CellPosition robot_pos{robot_x, robot_y};
	CellPosition target_pos{target_x, target_y};

	if (!robot_pos.is_in_radius(target_pos, radius_) ||
		!field.is_valid_position(target_pos)) {
		return AbilityResult{AbilityError::kOutOfRange};
	}

	Cell& target_cell = field.get_cell(target_pos);
	if (target_cell.has_robot() || !target_cell.is_passable()) {
		return AbilityResult{AbilityError::kInvalidTarget};
	}

	field.update_robot_position(robot, target_pos);

	return AbilityResult{};
}
