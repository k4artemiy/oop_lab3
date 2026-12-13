#pragma once

#include "constants.hpp"

struct CellPosition {
	int x, y;

	CellPosition shifted_pos(char move_direction) const {
		switch (move_direction) {
			case kMoveUp:
				return {x, y+1};
			case kMoveDown:
				return {x, y-1};
			case kMoveRight:
				return {x+1, y};
			case kMoveLeft:
				return {x-1, y};
			default:
				return {x, y};
		}
	}

	bool is_in_radius(CellPosition target, int radius) const {
		int dx = x - target.x;
		int dy = y - target.y;
		return (dx * dx + dy * dy <= radius * radius);
	}

	bool operator==(CellPosition other) const {
		return x == other.x && y == other.y;
	}

	bool operator!=(CellPosition other) const {
		return !(*this == other);
	}
};
