#pragma once

#include <memory>
#include <vector>
#include "Robot.hpp"

class RobotStorage {
private:
	std::vector<std::unique_ptr<Robot>> robots_;
	int next_robot_id_ = 1;

public:
	RobotStorage() = default;

	Robot& create_robot(int max_hp, int dmg, int max_mp, bool is_enemy);
	size_t get_robot_count() const;
	Robot& restore_robot(const RobotState& state);
	void remove_all_except(const Robot& robot_to_keep);
};
