#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include "../entities/Robot.hpp"
#include "../entities/RobotStorage.hpp"
#include "Level.hpp"

class LevelGenerator {
public:
	virtual ~LevelGenerator() = default;
	virtual void restore_seed(unsigned) {}

	virtual std::optional<size_t> get_level_count() const = 0;
	virtual Level generate_level(RobotStorage& storage, Robot& player, size_t level_index) const = 0;
	virtual std::string get_kind() const = 0;
};
