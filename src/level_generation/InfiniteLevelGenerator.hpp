#pragma once

#include <random>
#include "LevelGenerator.hpp"
#include "RandomLevelBuilder.hpp"

class InfiniteLevelGenerator : public LevelGenerator {
private:
	RandomLevelBuilder level_builder_;

public:
	InfiniteLevelGenerator(int width, int height, unsigned seed = std::random_device{}());

	std::optional<size_t> get_level_count() const override;
	Level generate_level(RobotStorage& storage, Robot& player, size_t level_index) const override;
	void restore_seed(unsigned seed) override { level_builder_.restore_seed(seed); }
	std::string get_kind() const override;
};
