#pragma once

#include <optional>
#include <string>
#include <vector>
#include "GameCommand.hpp"

class CommandCatalog {
private:
	struct Entry {
		GameCommand command;
		std::string name;
		char default_key;
	};

	std::vector<Entry> entries_;

	const Entry& find_entry(GameCommand command) const;

public:
	CommandCatalog();

	std::vector<GameCommand> get_all_commands() const;
	const std::string& get_name(GameCommand command) const;
	char get_default_key(GameCommand command) const;
	std::optional<GameCommand> find_by_name(const std::string& name) const;
};
