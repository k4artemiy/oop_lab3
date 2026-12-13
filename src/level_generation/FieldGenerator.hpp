#pragma once

#include "../field/Field.hpp"
#include "../status effects/StatusEffectFactory.hpp"
#include "Level.hpp"
#include "LevelDifficulty.hpp"

class FieldGenerator {
private:
	StatusEffectFactory status_factory_;

	void setup_arena(Field& field) const;
	void setup_walls(Field& field, unsigned seed) const;
	void unblock_corridor(Field& field) const;
	void unblock_robots(Field& field, const std::vector<Robot*>& robots) const;
	void unblock_cells_near_robot(Field& field, const Robot& robot) const;
	void setup_move_costs(Field& field, unsigned seed) const;
	void setup_cell_statuses(Field& field, unsigned seed, const LevelDifficulty& difficulty) const;
	unsigned hash_func(int x, int y, unsigned seed, unsigned salt) const;

public:
	void generate_terrain(Level& level, unsigned seed, const LevelDifficulty& difficulty) const;
};
