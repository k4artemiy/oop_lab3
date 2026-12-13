#pragma once

#include "../common/CellPosition.hpp"
#include "Cell.hpp"

#include <map>
#include <vector>

class Robot;

class Field {
private:
	int width_;
	int height_;
	std::vector<std::vector<Cell>> grid_;
	std::map<int, CellPosition> robot_positions_;
	CellPosition arena_position_;

	void ensure_valid_pos(CellPosition position) const;

public:
	Field(int width, int height);

	Field(Field&&) noexcept = default;
	Field& operator=(Field&&) noexcept = default;

	Field(const Field&) = delete;
	Field& operator=(const Field&) = delete;

	int get_width() const;
	int get_height() const;
	const Cell& get_cell(CellPosition position) const;
	Cell& get_cell(CellPosition position);
	CellPosition get_robot_position(int robot_id) const;

	void set_wall(CellPosition position);
	void remove_wall(CellPosition position);
	void set_cell_move_cost(CellPosition position, int move_cost);
	void set_robot(Robot& new_robot, CellPosition position);
	void update_robot_position(Robot& robot, CellPosition position);
	void remove_robot_from_field(int robot_id);
	void discover_cell(CellPosition position);

	void set_arena(CellPosition position);
	CellPosition get_arena_position() const;

	bool is_valid_position(CellPosition position) const;
};
