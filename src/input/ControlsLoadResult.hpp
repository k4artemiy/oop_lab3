#pragma once

#include <string>
#include <vector>
#include "KeyBindings.hpp"

class ControlsLoadResult {
private:
	KeyBindings key_bindings_;
	std::vector<std::string> problems_;

public:
	ControlsLoadResult(KeyBindings key_bindings, std::vector<std::string> problems);

	const KeyBindings& get_key_bindings() const;
	const std::vector<std::string>& get_problems() const;
	bool has_problems() const;
};
