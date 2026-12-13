#pragma once

#include <map>
#include <optional>
#include "GameCommand.hpp"

class KeyBindings {
private:
	std::map<GameCommand, char> key_by_command_;
	std::map<char, GameCommand> command_by_key_;

	explicit KeyBindings(std::map<GameCommand, char> key_by_command);

	friend class KeyBindingsBuilder;

public:
	static char normalize_key(char key);

	std::optional<GameCommand> find_command(char key) const;
	char get_key(GameCommand command) const;
};
