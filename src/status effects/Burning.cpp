#include <stdexcept>
#include "Burning.hpp"
#include "../common/constants.hpp"
#include "../entities/Robot.hpp"

std::unique_ptr<StatusEffect> Burning::clone() const {
	return std::make_unique<Burning>(*this);
}

std::string Burning::get_name() const {
	return "Burning";
}

StatusType Burning::get_type() const {
	return StatusType::kBurning;
}

void Burning::apply(Robot &robot) {
	turns_left_ += kBurningTurns;
}

bool Burning::tick(Robot& robot) {
	robot.take_damage(kBurningDmg);
	turns_left_ -= 1;
	if (turns_left_ == 0) {
		expired_ = true;
	}
	return expired_;
}

bool Burning::is_expired() const {
	return expired_;
}

int Burning::get_turns_left_count() const {
	return turns_left_;
}

std::vector<int> Burning::get_state() const {
	return {turns_left_};
}

void Burning::set_state(const std::vector<int>& values) {
	if (values.size() != 1 || values[0] < 0) {
		throw std::invalid_argument("Error: Wrong state of the burning status.");
	}
	turns_left_ = values[0];
	expired_ = false;
}
