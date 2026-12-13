#pragma once

#include <random>
#include <string>
#include <vector>
#include "LevelFileParser.hpp"
#include "LevelGenerator.hpp"
#include "LevelPopulator.hpp"

class FixedLevelGenerator : public LevelGenerator {
private:
	std::vector<std::string> level_file_paths_;
	unsigned seed_;
	LevelFileParser level_file_parser_;
	LevelPopulator populator_;

public:
	explicit FixedLevelGenerator(const std::string& directory_path, unsigned seed = std::random_device{}());

	std::optional<size_t> get_level_count() const override;
	Level generate_level(RobotStorage& storage, Robot& player, size_t level_index) const override;
	void restore_seed(unsigned seed) override { seed_ = seed; }
	std::string get_kind() const override;
};
