#include "RobotStorage.hpp"

#include <algorithm>
#include <stdexcept>

Robot& RobotStorage::create_robot(const int max_hp, const int dmg, const int max_mp, const bool is_enemy) {
	robots_.push_back(std::make_unique<Robot>(next_robot_id_, max_hp, dmg, max_mp, is_enemy));
	next_robot_id_++;
	return *robots_.back();
}

size_t RobotStorage::get_robot_count() const {
	return robots_.size();
}

void RobotStorage::remove_all_except(const Robot& robot_to_keep) {
	robots_.erase(std::remove_if(robots_.begin(), robots_.end(),
		[&robot_to_keep](const std::unique_ptr<Robot>& robot) { return robot.get() != &robot_to_keep; }),
		robots_.end());
}

Robot& RobotStorage::restore_robot(const RobotState& state) {
	for (const std::unique_ptr<Robot>& robot : robots_) {
		if (robot->get_id() == state.id) {
			throw std::invalid_argument("Error: Two saved robots have the same id.");
		}
	}
	robots_.push_back(std::make_unique<Robot>(state));
	next_robot_id_ = std::max(next_robot_id_, state.id + 1);
	return *robots_.back();
}
