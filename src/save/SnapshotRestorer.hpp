#pragma once

#include "../abilities/AbilityFactory.hpp"
#include "../status effects/StatusEffectFactory.hpp"
#include "GameSnapshot.hpp"
#include "RestoredGame.hpp"

class SnapshotRestorer {
private:
	AbilityFactory ability_factory_;
	StatusEffectFactory status_factory_;

	[[noreturn]] void fail(const std::string& message) const;
	void check_position_is_inside(const Field& field, CellPosition position, const std::string& what) const;

	std::unique_ptr<StatusEffect> restore_status(const StatusSnapshot& snapshot) const;
	void restore_terrain(Field& field, const LevelSnapshot& snapshot) const;
	void restore_robot(const RobotSnapshot& snapshot, RobotStorage& storage, Level& level) const;
	Level restore_level(const LevelSnapshot& snapshot, RobotStorage& storage) const;

public:
	RestoredGame restore(const GameSnapshot& snapshot) const;
};
