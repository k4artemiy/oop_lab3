#pragma once

#include "../abilities/Ability.hpp"

struct AbilitySnapshot {
	AbilityId ability_id = AbilityId::kAreaStrike;
	int upgrade_count = 0;
};
