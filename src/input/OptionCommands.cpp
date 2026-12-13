#include "OptionCommands.hpp"

size_t OptionCommands::get_option_count() const {
	return commands_.size();
}

std::optional<size_t> OptionCommands::find_option_index(const GameCommand command) const {
	for (size_t index = 0; index < commands_.size(); index++) {
		if (commands_[index] == command) {
			return index;
		}
	}
	return std::nullopt;
}

GameCommand OptionCommands::get_command(const size_t option_index) const {
	return commands_.at(option_index);
}
