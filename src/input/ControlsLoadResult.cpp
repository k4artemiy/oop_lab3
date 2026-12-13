#include "ControlsLoadResult.hpp"

ControlsLoadResult::ControlsLoadResult(KeyBindings key_bindings, std::vector<std::string> problems)
	: key_bindings_(std::move(key_bindings)),
	problems_(std::move(problems))
{}

const KeyBindings& ControlsLoadResult::get_key_bindings() const {
	return key_bindings_;
}

const std::vector<std::string>& ControlsLoadResult::get_problems() const {
	return problems_;
}

bool ControlsLoadResult::has_problems() const {
	return !problems_.empty();
}
