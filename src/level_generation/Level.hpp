#pragma once

#include <string>
#include <vector>
#include "../entities/Robot.hpp"
#include "../field/Field.hpp"

struct Level {
	std::string name;
	Field field;
	std::vector<Robot*> allies;
	std::vector<Robot*> enemies;
	Robot* player = nullptr;
	unsigned seed = 0;
};
