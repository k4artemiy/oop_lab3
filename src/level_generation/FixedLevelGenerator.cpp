#include "FixedLevelGenerator.hpp"

#include <algorithm>
#include <filesystem>
#include <stdexcept>

#include "../common/constants.hpp"

FixedLevelGenerator::FixedLevelGenerator(const std::string& directory_path, const unsigned seed)
	: seed_(seed)
{
	if (!std::filesystem::is_directory(directory_path)) {
		throw std::runtime_error("The levels folder '" + directory_path + "' was not found.");
	}

	for (const auto& entry : std::filesystem::directory_iterator(directory_path)) {
		if (entry.is_regular_file() && entry.path().extension() == kLevelFileExtension) {
			level_file_paths_.push_back(entry.path().string());
		}
	}
	if (level_file_paths_.empty()) {
		throw std::runtime_error("The levels folder '" + directory_path + "' has no level files (*" +
			kLevelFileExtension + ").");
	}
	std::sort(level_file_paths_.begin(), level_file_paths_.end());

	for (const std::string& path : level_file_paths_) {
		level_file_parser_.parse(path);
	}
}

std::optional<size_t> FixedLevelGenerator::get_level_count() const {
	return level_file_paths_.size();
}

Level FixedLevelGenerator::generate_level(RobotStorage& storage, Robot& player, const size_t level_index) const {
	ParsedLevel parsed_level = level_file_parser_.parse(level_file_paths_.at(level_index));
	const unsigned level_seed = seed_ + static_cast<unsigned>(level_index) * kLevelSeedStep;
	return populator_.populate(parsed_level.name, std::move(parsed_level.field), parsed_level.spawn_plan,
		storage, player, level_seed);
}

std::string FixedLevelGenerator::get_kind() const {
	return "fixed";
}
