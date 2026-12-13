#include "CommandReader.hpp"

CommandReader::CommandReader(KeyReader& key_reader, KeyBindings key_bindings)
	: key_reader_(key_reader),
	key_bindings_(std::move(key_bindings))
{}

std::optional<GameCommand> CommandReader::read_command() {
	return key_bindings_.find_command(key_reader_.read_key());
}

const KeyBindings& CommandReader::get_key_bindings() const {
	return key_bindings_;
}
