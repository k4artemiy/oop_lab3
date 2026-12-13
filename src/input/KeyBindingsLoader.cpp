#include "KeyBindingsLoader.hpp"

#include <fstream>

void KeyBindingsLoader::parse_line(const std::string& line, const int line_number, KeyBindingsBuilder& builder,
		std::vector<std::string>& problems) const {
	const std::string content = text_tools_.trim(line);
	if (content.empty() || content[0] == '#') {
		return;
	}

	const std::string prefix = "Line " + std::to_string(line_number) + ": ";
	const size_t separator_position = content.find('=');
	if (separator_position == std::string::npos) {
		problems.push_back(prefix + "expected format 'command = key'.");
		return;
	}

	const std::string command_name = text_tools_.to_lower(text_tools_.trim(content.substr(0, separator_position)));
	const std::string key_text = text_tools_.trim(content.substr(separator_position + 1));

	const std::optional<GameCommand> command = catalog_.find_by_name(command_name);
	if (!command.has_value()) {
		problems.push_back(prefix + "unknown command '" + command_name + "'.");
		return;
	}
	if (key_text.size() != 1) {
		problems.push_back(prefix + "key of command '" + command_name + "' must be a single character.");
		return;
	}

	builder.add_binding(*command, key_text[0]);
}

KeyBindings KeyBindingsLoader::create_default_bindings() const {
	KeyBindingsBuilder builder;
	for (const GameCommand command : catalog_.get_all_commands()) {
		builder.add_binding(command, catalog_.get_default_key(command));
	}
	return builder.build();
}

ControlsLoadResult KeyBindingsLoader::load(const std::string& file_path) const {
	std::ifstream file(file_path);
	if (!file.is_open()) {
		return ControlsLoadResult(create_default_bindings(),
			{"Controls file '" + file_path + "' was not found or can't be opened."});
	}

	KeyBindingsBuilder builder;
	std::vector<std::string> problems;
	std::string line;
	int line_number = 0;

	while (std::getline(file, line)) {
		line_number++;
		if (line_number == 1) {
			text_tools_.remove_byte_order_mark(line);
		}
		parse_line(line, line_number, builder, problems);
	}

	for (const std::string& problem : builder.get_problems()) {
		problems.push_back(problem);
	}

	if (!problems.empty()) {
		return ControlsLoadResult(create_default_bindings(), problems);
	}
	return ControlsLoadResult(builder.build(), {});
}
