#include "SaveSystem.hpp"

#include <stdexcept>

void SaveSystem::ensure_matches_generator(const GameSnapshot& snapshot, const LevelGenerator& generator) const {
	const GeneratorInfo current = capturer_.describe_generator(generator);

	if (snapshot.generator.kind != current.kind) {
		throw std::runtime_error("The save was made in the '" + snapshot.generator.kind +
			"' mode, but this game runs in the '" + current.kind + "' mode.");
	}
	if (snapshot.generator.level_count != current.level_count) {
		throw std::runtime_error("The save has a different number of levels than this game.");
	}
	if (current.level_count.has_value() && snapshot.level_index >= *current.level_count) {
		throw std::runtime_error("The saved level number is bigger than the number of levels of this game.");
	}
}

void SaveSystem::save(const std::string& file_path, const LevelGenerator& generator, const size_t level_index,
		const Level& level, const LevelTurnState& turn_state) const {
	writer_.write_to_file(capturer_.capture(generator, level_index, level, turn_state), file_path);
}

RestoredGame SaveSystem::load(const std::string& file_path, const LevelGenerator& generator) const {
	const GameSnapshot snapshot = reader_.read_file(file_path);
	ensure_matches_generator(snapshot, generator);
	return restorer_.restore(snapshot);
}
