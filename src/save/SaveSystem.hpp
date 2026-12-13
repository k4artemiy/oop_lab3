#pragma once

#include <string>
#include "../core/LevelTurnState.hpp"
#include "../level_generation/Level.hpp"
#include "../level_generation/LevelGenerator.hpp"
#include "RestoredGame.hpp"
#include "SaveFileReader.hpp"
#include "SaveFileWriter.hpp"
#include "SnapshotCapturer.hpp"
#include "SnapshotRestorer.hpp"

class SaveSystem {
private:
	SnapshotCapturer capturer_;
	SaveFileWriter writer_;
	SaveFileReader reader_;
	SnapshotRestorer restorer_;

	void ensure_matches_generator(const GameSnapshot& snapshot, const LevelGenerator& generator) const;

public:
	void save(const std::string& file_path, const LevelGenerator& generator, size_t level_index,
		const Level& level, const LevelTurnState& turn_state) const;

	RestoredGame load(const std::string& file_path, const LevelGenerator& generator) const;
};
