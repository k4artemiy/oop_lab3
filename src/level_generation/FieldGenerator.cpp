#include "FieldGenerator.hpp"

#include "../common/constants.hpp"
#include "../entities/Robot.hpp"

unsigned FieldGenerator::hash_func(int x, int y, unsigned seed, unsigned salt) const {
	unsigned ux = static_cast<unsigned>(x);
	unsigned uy = static_cast<unsigned>(y);

	unsigned h = seed + salt + (ux * kHashPrime1) + (uy * kHashPrime2);

	h ^= (h >> 13);
	h *= kHashMix;
	h ^= (h >> 15);

	return h;
}

void FieldGenerator::setup_arena(Field& field) const {
	CellPosition arena_position = {field.get_width() / 2, field.get_height() / 2};
	field.set_arena(arena_position);
}

void FieldGenerator::setup_walls(Field& field, unsigned seed) const {
	int width = field.get_width();
	int height = field.get_height();

	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			CellPosition position {x, y};
			const Cell& cell = field.get_cell(position);

			if (cell.has_robot() || cell.is_arena()) {
				continue;
			}

			unsigned hash = hash_func(x, y, seed, kWallSalt);

			if (hash % 100 < static_cast<unsigned>(kWallPercentage)) {
				field.set_wall(position);
			}
		}
	}
}

void FieldGenerator::unblock_corridor(Field& field) const {
	int width = field.get_width();
	int corridor_y = field.get_height() / 2;

	for (int x = 0; x < width; x++) {
		CellPosition position = {x, corridor_y};
		if (!field.get_cell(position).is_passable()) {
			field.remove_wall(position);
		}
	}
}

void FieldGenerator::unblock_cells_near_robot(Field& field, const Robot& robot) const {
	CellPosition position = field.get_robot_position(robot.get_id());
	const std::vector directions = {kMoveUp, kMoveDown, kMoveLeft, kMoveRight};

	for (char direction : directions) {
		CellPosition near_cell = position.shifted_pos(direction);
		if (field.is_valid_position(near_cell) &&
			!field.get_cell(near_cell).is_passable()) {
			field.remove_wall(near_cell);
		}
	}
}

void FieldGenerator::unblock_robots(Field& field, const std::vector<Robot*>& robots) const {
	for (const Robot* robot : robots) {
		unblock_cells_near_robot(field, *robot);
	}
}

void FieldGenerator::setup_move_costs(Field& field, unsigned seed) const {
	int width = field.get_width();
	int height = field.get_height();

	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			CellPosition position {x, y};
			const Cell& cell = field.get_cell(position);

			if (!cell.is_passable()) {
				continue;
			}

			unsigned hash = hash_func(x, y, seed, kMoveCostSalt);

			int chance = static_cast<int>(hash % 100);
			if (chance < kBaseCostPercentage) {
				continue;
			}

			int cost = kMinMoveCost + (chance - kBaseCostPercentage) *
				(kMaxMoveCost - kMinMoveCost + 1) / (100 - kBaseCostPercentage);

			field.set_cell_move_cost(position, cost);
		}
	}
}

void FieldGenerator::setup_cell_statuses(Field& field, unsigned seed, const LevelDifficulty& difficulty) const {
	const std::vector<StatusType> status_types = status_factory_.get_all_types();
	int width = field.get_width();
	int height = field.get_height();

	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			CellPosition position{x, y};
			Cell& cell = field.get_cell(position);

			if (!cell.is_passable() || cell.is_arena() || cell.has_robot()) {
				continue;
			}

			unsigned hash = hash_func(x, y, seed, kCellStatusSalt);
			int chance = static_cast<int>(hash % 100);

			int status_count = 0;

			if (chance < difficulty.get_two_status_threshold()) {
				status_count = 2;
			} else if (chance < difficulty.get_one_status_threshold()) {
				status_count = 1;
			}

			for (int i = 0; i < status_count; i++) {
				unsigned pick_hash = hash_func(x, y, seed + i, kCellStatusSalt);
				const StatusType type = status_types[pick_hash % status_types.size()];
				cell.add_status(status_factory_.create(type));
			}
		}
	}
}

void FieldGenerator::generate_terrain(Level& level, const unsigned seed, const LevelDifficulty& difficulty) const {
	setup_arena(level.field);
	setup_walls(level.field, seed);
	unblock_corridor(level.field);
	unblock_robots(level.field, level.allies);
	unblock_robots(level.field, level.enemies);
	setup_move_costs(level.field, seed);
	setup_cell_statuses(level.field, seed, difficulty);
}
