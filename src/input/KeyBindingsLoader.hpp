#pragma once

#include <string>
#include "../common/TextTools.hpp"
#include "CommandCatalog.hpp"
#include "ControlsLoadResult.hpp"
#include "KeyBindingsBuilder.hpp"

class KeyBindingsLoader {
private:
	CommandCatalog catalog_;
	TextTools text_tools_;

	void parse_line(const std::string& line, int line_number, KeyBindingsBuilder& builder,
		std::vector<std::string>& problems) const;

public:
	KeyBindingsLoader() = default;

	KeyBindings create_default_bindings() const;
	ControlsLoadResult load(const std::string& file_path) const;
};
