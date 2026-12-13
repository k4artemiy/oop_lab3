#include <stdexcept>
#include "Slowdown.hpp"

std::unique_ptr<StatusEffect> Slowdown::clone() const {
	return std::make_unique<Slowdown>(*this);
}

std::string Slowdown::get_name() const {
	return "Slowdown";
}

StatusType Slowdown::get_type() const {
	return StatusType::kSlowdown;
}

void Slowdown::apply(Robot &robot) {
	turns_left_ += 1;
}

bool Slowdown::tick(Robot& robot) {
	if (turns_active_ == 0) {
		turns_active_++;
		return false;
	}

	turns_left_ -= 1;
	if (turns_left_ == 0) {
		expired_ = true;
	}
	return expired_;
}

bool Slowdown::is_expired() const {
	return expired_;
}

std::vector<int> Slowdown::get_state() const {
	return {turns_left_, turns_active_};
}

void Slowdown::set_state(const std::vector<int>& values) {
	if (values.size() != 2 || values[0] < 0 || values[1] < 0) {
		throw std::invalid_argument("Error: Wrong state of the slowdown status.");
	}
	turns_left_ = values[0];
	turns_active_ = values[1];
	expired_ = false;
}
