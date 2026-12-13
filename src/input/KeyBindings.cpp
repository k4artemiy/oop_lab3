#include "KeyBindings.hpp"

#include <cctype>

KeyBindings::KeyBindings(std::map<GameCommand, char> key_by_command)
	: key_by_command_(std::move(key_by_command))
{
	for (const auto& [command, key] : key_by_command_) {
		command_by_key_[key] = command;
	}
}

char KeyBindings::normalize_key(const char key) {
	return static_cast<char>(std::toupper(static_cast<unsigned char>(key)));
}

std::optional<GameCommand> KeyBindings::find_command(const char key) const {
	const auto found = command_by_key_.find(normalize_key(key));
	if (found == command_by_key_.end()) {
		return std::nullopt;
	}
	return found->second;
}

char KeyBindings::get_key(const GameCommand command) const {
	return key_by_command_.at(command);
}
