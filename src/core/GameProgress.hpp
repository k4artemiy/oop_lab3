#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include "GameState.hpp"

class GameProgress {
private:
	GameState state_;
	size_t level_number_;
	std::optional<size_t> level_count_;
	std::string level_name_;

public:
	GameProgress(GameState state, size_t level_number, std::optional<size_t> level_count, std::string level_name);

	GameState get_state() const;
	size_t get_level_number() const;
	std::optional<size_t> get_level_count() const;
	const std::string& get_level_name() const;
};
