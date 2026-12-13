#pragma once

#include <vector>
#include "AbilityHit.hpp"

enum class AbilityError {
	kNone,
	kNoMp,
	kOutOfRange,
	kInvalidTarget,
	kNeedToChoose,
	kNotUnlocked,
	kOverloaded
};

struct AbilityResult {
	AbilityError error = AbilityError::kNone;
	int mp_spent = 0;
	std::vector<AbilityHit> hits;

	bool is_valid() const {
		return error == AbilityError::kNone;
	}
};
