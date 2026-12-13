#pragma once

struct AbilityHit {
	int target_id = -1;
	int amount = 0;
	bool is_attack = false;
	bool target_killed = false;
	bool target_enemy = false;
	bool target_player = false;
};
