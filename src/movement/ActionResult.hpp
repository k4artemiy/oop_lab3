#pragma once
#include "MoveResult.hpp"
#include "../abilities/AbilityResult.hpp"

struct ActionResult {
	MoveError move_error = MoveError::kNone;
	AbilityError ability_error = AbilityError::kNone;

	bool occurred = false;

	bool is_attack = false;
	int source_id = -1;
	bool source_is_enemy = false;
	bool source_is_player = false;
	int source_level_prev = -1;
	int source_level_new = -1;
	int target_id = -1;
	bool target_is_enemy = false;
	bool target_is_player = false;
	int amount = 0;
	bool target_killed = false;

	bool victory = false;
	bool defeat = false;
};
