#include <stdexcept>
#include "Overload.hpp"

std::unique_ptr<StatusEffect> Overload::clone() const {
	return std::make_unique<Overload>(*this);
}

std::string Overload::get_name() const {
	return "Overload";
}

StatusType Overload::get_type() const {
	return StatusType::kOverload;
}

void Overload::apply(Robot& robot) {
}

bool Overload::tick(Robot &robot) {
	return expired_;
}

bool Overload::is_expired() const {
	return expired_;
}

void Overload::consume() {
	expired_ = true;
}

std::vector<int> Overload::get_state() const {
	return {};
}

void Overload::set_state(const std::vector<int>& values) {
	if (!values.empty()) {
		throw std::invalid_argument("Error: Wrong state of the overload status.");
	}
	expired_ = false;
}
