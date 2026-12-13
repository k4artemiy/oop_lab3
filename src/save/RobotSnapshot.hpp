#pragma once

#include <vector>
#include "../common/CellPosition.hpp"
#include "../entities/RobotState.hpp"
#include "AbilitySnapshot.hpp"
#include "StatusSnapshot.hpp"

struct RobotSnapshot {
	RobotState state;
	CellPosition position = {0, 0};
	std::vector<AbilitySnapshot> abilities;
	std::vector<StatusSnapshot> statuses;
};
