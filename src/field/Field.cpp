#include <vector>
#include <algorithm>
#include <stdexcept>

#include "../field/Field.hpp"
#include "../common/constants.hpp"
#include "../entities/Robot.hpp"
#include "Cell.hpp"

Field::Field(int width, int height)
	: width_(std::clamp(width, kMinWidth, kMaxWidth)),
	height_(std::clamp(height, kMinHeight, kMaxHeight))
{
	grid_.resize(width_);
	for (int i = 0; i < width_; i++) {
		grid_[i].resize(height_);
	}
}

void Field::ensure_valid_pos(CellPosition position) const {
	if (!is_valid_position(position)) {
		throw std::out_of_range(
			"Error: Position (" + std::to_string(position.x) + ", " +
			std::to_string(position.y) + ") is out of field's range.");
	}
}

int Field::get_width() const {
	return width_;
}

int Field::get_height() const {
	return height_;
}

const Cell &Field::get_cell(CellPosition position) const {
	ensure_valid_pos(position);
	return grid_[position.x][position.y];
}

Cell &Field::get_cell(CellPosition position) {
	ensure_valid_pos(position);
	return grid_[position.x][position.y];
}

CellPosition Field::get_robot_position(int robot_id) const {
	auto robot_position = robot_positions_.find(robot_id);
	if (robot_position == robot_positions_.end()) {
		return {-1, -1};
	}
	return robot_position->second;
}

void Field::set_wall(CellPosition position) {
	ensure_valid_pos(position);
	grid_[position.x][position.y].set_passability(false);
}

void Field::remove_wall(CellPosition position) {
	ensure_valid_pos(position);
	grid_[position.x][position.y].set_passability(true);
}

void Field::set_cell_move_cost(CellPosition position, int move_cost) {
	ensure_valid_pos(position);
	grid_[position.x][position.y].set_move_cost(move_cost);
}

void Field::set_robot(Robot &new_robot, const CellPosition position) {
	ensure_valid_pos(position);
	grid_[position.x][position.y].set_robot(&new_robot);
	robot_positions_[new_robot.get_id()] = position;
}

void Field::update_robot_position(Robot &robot, CellPosition position) {
	ensure_valid_pos(position);
	CellPosition old_coordinates = robot_positions_[robot.get_id()];
	grid_[old_coordinates.x][old_coordinates.y].remove_robot();
	grid_[position.x][position.y].set_robot(&robot);

	Cell& new_cell = get_cell(position);
	if (new_cell.has_statuses()) {
		for (const auto& status : new_cell.get_cell_statuses()) {
			robot.add_status(status->clone());
		}
		new_cell.remove_last_status();
	}

	robot_positions_[robot.get_id()] = position;
}

void Field::remove_robot_from_field(int robot_id) {
	CellPosition target_cell = robot_positions_.at(robot_id);
	grid_[target_cell.x][target_cell.y].remove_robot();
	robot_positions_.erase(robot_id);
}

void Field::discover_cell(CellPosition position) {
	ensure_valid_pos(position);
	grid_[position.x][position.y].set_discovered();
}

void Field::set_arena(CellPosition position) {
	ensure_valid_pos(position);
	arena_position_ = position;
	grid_[position.x][position.y].set_arena(true);
}

CellPosition Field::get_arena_position() const {
	return arena_position_;
}

bool Field::is_valid_position(CellPosition position) const {
	return (position.x >= 0 && position.y >= 0 && position.x < width_ && position.y < height_);
}
