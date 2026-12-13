#include "InfiniteLevelGenerator.hpp"

InfiniteLevelGenerator::InfiniteLevelGenerator(const int width, const int height, const unsigned seed)
	: level_builder_(width, height, seed)
{}

std::optional<size_t> InfiniteLevelGenerator::get_level_count() const {
	return std::nullopt;
}

Level InfiniteLevelGenerator::generate_level(RobotStorage& storage, Robot& player, const size_t level_index) const {
	return level_builder_.build(storage, player, level_index, LevelDifficulty::Mode::kEndless);
}

std::string InfiniteLevelGenerator::get_kind() const {
	return "endless";
}
