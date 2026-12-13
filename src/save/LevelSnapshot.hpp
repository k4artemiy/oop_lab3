#pragma once

#include <string>
#include <vector>
#include "../common/CellPosition.hpp"
#include "CellSnapshot.hpp"
#include "RobotSnapshot.hpp"

struct LevelSnapshot {
	std::string name;
	unsigned seed = 0;
	int width = 0;
	int height = 0;
	CellPosition arena_position = {0, 0};
	std::vector<CellSnapshot> cells;
	std::vector<RobotSnapshot> robots;
};
