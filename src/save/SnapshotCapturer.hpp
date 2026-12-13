#pragma once

#include <memory>
#include <vector>
#include "../core/LevelTurnState.hpp"
#include "../level_generation/Level.hpp"
#include "../level_generation/LevelGenerator.hpp"
#include "../status effects/StatusEffect.hpp"
#include "GameSnapshot.hpp"

class SnapshotCapturer {
private:
	std::vector<StatusSnapshot> capture_statuses(const std::vector<std::unique_ptr<StatusEffect>>& statuses) const;
	std::vector<AbilitySnapshot> capture_abilities(const Robot& robot) const;
	RobotSnapshot capture_robot(const Robot& robot, const Field& field) const;
	std::vector<CellSnapshot> capture_cells(const Field& field) const;
	LevelSnapshot capture_level(const Level& level) const;

public:
	GeneratorInfo describe_generator(const LevelGenerator& generator) const;

	GameSnapshot capture(const LevelGenerator& generator, size_t level_index, const Level& level,
		const LevelTurnState& turn_state) const;
};
