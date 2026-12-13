#pragma once

#include <cstddef>
#include <memory>
#include "../core/LevelTurnState.hpp"
#include "../entities/RobotStorage.hpp"
#include "../level_generation/Level.hpp"

struct RestoredGame {
	RobotStorage storage;
	std::unique_ptr<Level> level;
	size_t level_index = 0;
	LevelTurnState turn_state;
};
