#include "../field/Cell.hpp"
#include "../entities/Robot.hpp"
#include "../common/constants.hpp"
#include <stdexcept>

Cell::Cell()
	: occupying_robot_(nullptr),
	is_passable_(true),
	move_cost_(1),
	is_discovered_(false),
	is_arena_(false)
{}

void Cell::ensure_can_place_wall() const {
	if (occupying_robot_ != nullptr) {
		throw std::logic_error("Error: Can't place wall on this cell.");
	}
}

void Cell::ensure_can_place_robot() const {
	if (!is_passable_ || occupying_robot_ != nullptr) {
		throw std::logic_error("Error: Can't place robot on this cell.");
		}
}

bool Cell::is_passable() const {
	return is_passable_;
}

void Cell::set_passability(bool isPassable) {
	ensure_can_place_wall();

	is_passable_ = isPassable;
}

bool Cell::has_robot() const {
	return occupying_robot_ != nullptr;
}

Robot& Cell::get_robot() const {
	return *occupying_robot_;
}

void Cell::set_robot(Robot* new_robot) {
	ensure_can_place_robot();

	occupying_robot_ = new_robot;
}

void Cell::remove_robot() {
	occupying_robot_ = nullptr;
}

void Cell::set_arena(bool is_arena) {
	is_arena_ = is_arena;
}

bool Cell::is_arena() const {
	return is_arena_;
}

void Cell::set_move_cost(int move_cost) {
	if (move_cost < 1) {
		return;
	}
	move_cost_ = move_cost;
}

int Cell::get_move_cost() const {
	return move_cost_;
}

void Cell::set_discovered(){
	is_discovered_ = true;
}

bool Cell::is_discovered() const {
	return is_discovered_;
}

void Cell::add_status(std::unique_ptr<StatusEffect> status) {
	if (status && cell_statuses_.size() < kMaxStatusPerCell) {
		cell_statuses_.push_back(std::move(status));
	}
}

size_t Cell::get_status_count() const {
	return cell_statuses_.size();
}

bool Cell::has_statuses() const {
	return !cell_statuses_.empty();
}

const std::vector<std::unique_ptr<StatusEffect>> &Cell::get_cell_statuses() const {
	return cell_statuses_;
}

void Cell::remove_last_status() {
	if (!cell_statuses_.empty()) {
		cell_statuses_.pop_back();
	}
}
