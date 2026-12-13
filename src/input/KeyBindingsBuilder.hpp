#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>
#include "CommandCatalog.hpp"
#include "KeyBindings.hpp"

class KeyBindingsBuilder {
private:
	CommandCatalog catalog_;
	std::map<GameCommand, char> key_by_command_;
	std::map<char, GameCommand> command_by_key_;
	std::set<GameCommand> mentioned_commands_;
	std::vector<std::string> problems_;

public:
	KeyBindingsBuilder() = default;

	void add_binding(GameCommand command, char key);

	std::vector<std::string> get_problems() const;
	bool is_valid() const;
	KeyBindings build() const;
};
