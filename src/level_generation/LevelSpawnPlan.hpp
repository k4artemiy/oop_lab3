#pragma once

#include <vector>
#include "../common/CellPosition.hpp"
#include "../common/constants.hpp"

struct LevelSpawnPlan {
	CellPosition player_position = {0, 0};
	std::vector<CellPosition> ally_positions;
	std::vector<CellPosition> enemy_positions;
	int enemy_rank = kLevelStart;
	int enemy_base_hp = kBasicHp;
	int enemy_base_damage = kBasicDmg;
	int enemy_base_energy = kBasicMp;
};
