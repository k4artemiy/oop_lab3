#pragma once

#include <optional>
#include "../common/CellPosition.hpp"

struct LevelTurnState {
	int current_turn = 1;
	bool is_player_movement_blocked = false;
	bool ability_menu_open = false;
	std::optional<CellPosition> cursor;
	size_t ability_index = 0;
};
