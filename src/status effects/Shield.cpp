#include <stdexcept>
#include "Shield.hpp"
#include <cmath>
#include "../entities/Robot.hpp"

Shield::Shield(int amount) : amount_(amount) {}

std::unique_ptr<StatusEffect> Shield::clone() const {
	return std::make_unique<Shield>(*this);
}

std::string Shield::get_name() const {
	return "Shield";
}

StatusType Shield::get_type() const {
	return StatusType::kShield;
}

void Shield::apply(Robot &robot) {
	block_ = std::min(block_ + amount_, robot.get_max_hp());
}

bool Shield::tick(Robot &robot) {
	expired_ = block_ <= 0;
	return expired_;
}

bool Shield::is_expired() const {
	return expired_;
}

void Shield::absorb(int &damage) {
	if (damage <= 0 || block_ <= 0) {
		return;
	}
	if (block_ >= damage) {
		block_ -= damage;
		damage = 0;
	} else {
		damage -= block_;
		block_ = 0;
	}
}

int Shield::get_block() const {
	return block_;
}

std::vector<int> Shield::get_state() const {
	return {amount_, block_};
}

void Shield::set_state(const std::vector<int>& values) {
	if (values.size() != 2 || values[0] <= 0 || values[1] < 0) {
		throw std::invalid_argument("Error: Wrong state of the shield status.");
	}
	amount_ = values[0];
	block_ = values[1];
	expired_ = false;
}
