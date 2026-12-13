#pragma once

#include <optional>
#include "GameCommand.hpp"
#include "KeyBindings.hpp"
#include "KeyReader.hpp"

class CommandReader {
private:
	KeyReader& key_reader_;
	KeyBindings key_bindings_;

public:
	CommandReader(KeyReader& key_reader, KeyBindings key_bindings);

	std::optional<GameCommand> read_command();

	const KeyBindings& get_key_bindings() const;
};
