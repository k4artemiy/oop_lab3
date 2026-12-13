#pragma once

#include "../entities/Robot.hpp"
#include "../entities/RobotStorage.hpp"
#include "../field/Field.hpp"
#include "FieldGenerator.hpp"
#include "Level.hpp"
#include "LevelDifficulty.hpp"
#include "LevelPopulator.hpp"
#include "LevelSpawnPlan.hpp"

class RandomLevelBuilder {
private:
	int width_;
	int height_;
	unsigned seed_;
	LevelPopulator populator_;
	FieldGenerator field_generator_;

	LevelSpawnPlan create_spawn_plan(const Field& field, const LevelDifficulty& difficulty) const;

public:
	RandomLevelBuilder(int width, int height, unsigned seed);

	void restore_seed(unsigned seed) { seed_ = seed; }
	Level build(RobotStorage& storage, Robot& player, size_t level_index,
		LevelDifficulty::Mode mode = LevelDifficulty::Mode::kCampaign) const;
};
