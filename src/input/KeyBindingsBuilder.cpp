#include "KeyBindingsBuilder.hpp"

#include <cctype>
#include <stdexcept>

void KeyBindingsBuilder::add_binding(const GameCommand command, const char key) {
	const std::string& command_name = catalog_.get_name(command);

	if (!mentioned_commands_.insert(command).second) {
		problems_.push_back("Command '" + command_name + "' is assigned more than once.");
		return;
	}

	const char normalized_key = KeyBindings::normalize_key(key);
	if (!std::isgraph(static_cast<unsigned char>(normalized_key))) {
		problems_.push_back("Key of command '" + command_name + "' must be a printable character.");
		return;
	}

	const auto key_owner = command_by_key_.find(normalized_key);
	if (key_owner != command_by_key_.end()) {
		problems_.push_back(std::string("Key '") + normalized_key + "' is assigned to both '" +
			catalog_.get_name(key_owner->second) + "' and '" + command_name + "'.");
		return;
	}

	key_by_command_[command] = normalized_key;
	command_by_key_[normalized_key] = command;
}

std::vector<std::string> KeyBindingsBuilder::get_problems() const {
	std::vector<std::string> problems = problems_;
	for (const GameCommand command : catalog_.get_all_commands()) {
		if (mentioned_commands_.count(command) == 0) {
			problems.push_back("Command '" + catalog_.get_name(command) + "' has no key assigned.");
		}
	}
	return problems;
}

bool KeyBindingsBuilder::is_valid() const {
	return get_problems().empty();
}

KeyBindings KeyBindingsBuilder::build() const {
	if (!is_valid()) {
		throw std::logic_error("Error: Can't build key bindings, because they have problems.");
	}
	return KeyBindings(key_by_command_);
}
