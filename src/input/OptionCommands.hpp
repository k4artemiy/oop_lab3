#pragma once

#include <array>
#include <optional>
#include "GameCommand.hpp"

class OptionCommands {
private:
	std::array<GameCommand, 4> commands_ = {
		GameCommand::kOption1, GameCommand::kOption2, GameCommand::kOption3, GameCommand::kOption4
	};

public:
	size_t get_option_count() const;
	std::optional<size_t> find_option_index(GameCommand command) const;
	GameCommand get_command(size_t option_index) const;
};
