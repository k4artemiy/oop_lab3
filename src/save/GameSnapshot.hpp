#pragma once

#include <cstddef>
#include "../core/LevelTurnState.hpp"
#include "GeneratorInfo.hpp"
#include "LevelSnapshot.hpp"

struct GameSnapshot {
	GeneratorInfo generator;
	size_t level_index = 0;
	LevelTurnState turn_state;
	LevelSnapshot level;
};
