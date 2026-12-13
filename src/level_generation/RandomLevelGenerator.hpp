#pragma once

#include <random>
#include "LevelGenerator.hpp"
#include "RandomLevelBuilder.hpp"

template <size_t LevelCount>
class RandomLevelGenerator : public LevelGenerator {
	static_assert(LevelCount > 0, "There must be at least one level.");

private:
	RandomLevelBuilder level_builder_;

public:
	RandomLevelGenerator(const int width, const int height, const unsigned seed = std::random_device{}())
		: level_builder_(width, height, seed)
	{}

	std::optional<size_t> get_level_count() const override {
		return LevelCount;
	}

	Level generate_level(RobotStorage& storage, Robot& player, const size_t level_index) const override {
		return level_builder_.build(storage, player, level_index);
	}

	void restore_seed(unsigned seed) override { level_builder_.restore_seed(seed); }
	std::string get_kind() const override {
		return "random";
	}
};
