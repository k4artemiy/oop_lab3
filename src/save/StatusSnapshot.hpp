#pragma once

#include <vector>
#include "../status effects/StatusEffect.hpp"

struct StatusSnapshot {
	StatusType type = StatusType::kSlowdown;
	std::vector<int> values;
};
