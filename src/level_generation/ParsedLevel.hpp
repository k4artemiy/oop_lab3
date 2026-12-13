#pragma once

#include <string>
#include "../field/Field.hpp"
#include "LevelSpawnPlan.hpp"

struct ParsedLevel {
	std::string name;
	Field field;
	LevelSpawnPlan spawn_plan;
};
