#include "RandomLevelBuilder.hpp"

#include "../common/constants.hpp"
#include "LevelDifficulty.hpp"

RandomLevelBuilder::RandomLevelBuilder(const int width, const int height, const unsigned seed)
	: width_(width),
	height_(height),
	seed_(seed)
{}

LevelSpawnPlan RandomLevelBuilder::create_spawn_plan(const Field& field, const LevelDifficulty& difficulty) const {
	LevelSpawnPlan plan;
	difficulty.configure_enemies(plan);

	const int robots_per_team = (field.get_height() - 1) / 2;
	const int ally_x = 1;
	const int enemy_x = field.get_width() - 2;

	for (int i = 0; i < robots_per_team; i++) {
		const int y = 1 + i * 2;
		if (i == 0) {
			plan.player_position = {ally_x, y};
		} else {
			plan.ally_positions.push_back({ally_x, y});
		}
		plan.enemy_positions.push_back({enemy_x, y});
	}
	return plan;
}

Level RandomLevelBuilder::build(RobotStorage& storage, Robot& player, const size_t level_index,
		const LevelDifficulty::Mode mode) const {
	const LevelDifficulty difficulty(level_index, mode);
	const unsigned level_seed = seed_ + static_cast<unsigned>(level_index) * kLevelSeedStep;

	Field field(width_, height_);
	const LevelSpawnPlan plan = create_spawn_plan(field, difficulty);
	Level level = populator_.populate("", std::move(field), plan, storage, player, level_seed);

	field_generator_.generate_terrain(level, level_seed, difficulty);
	return level;
}
