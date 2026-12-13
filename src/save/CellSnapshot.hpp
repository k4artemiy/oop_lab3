#pragma once

#include <vector>
#include "../common/CellPosition.hpp"
#include "StatusSnapshot.hpp"

struct CellSnapshot {
	CellPosition position = {0, 0};
	bool is_passable = true;
	int move_cost = 1;
	bool is_discovered = false;
	std::vector<StatusSnapshot> statuses;
};
