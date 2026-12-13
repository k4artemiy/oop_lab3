#include <memory>
#include <vector>
#include "../status effects/StatusEffect.hpp"

#pragma once

class Robot;

class Cell {
private:
	Robot* occupying_robot_;
	bool is_passable_;
	int move_cost_;
	bool is_discovered_;
	bool is_arena_;

	void ensure_can_place_wall() const;
	void ensure_can_place_robot() const;

	std::vector<std::unique_ptr<StatusEffect>> cell_statuses_;

public:
	Cell();

	Cell(Cell&&) noexcept = default;
	Cell& operator=(Cell&&) noexcept = default;

	Cell(const Cell&) = delete;
	Cell& operator=(const Cell&) = delete;

	bool is_passable() const;
	void set_passability(bool isPassable);

	bool has_robot() const;
	Robot& get_robot() const;
	void set_robot(Robot* new_robot);
	void remove_robot();

	void set_arena(bool is_arena);
	bool is_arena() const;

	void set_move_cost(int move_cost);
	int get_move_cost() const;

	void set_discovered();
	bool is_discovered() const;

	void add_status(std::unique_ptr<StatusEffect> status);
	size_t get_status_count() const;
	bool has_statuses() const;
	const std::vector<std::unique_ptr<StatusEffect>>& get_cell_statuses() const;
	void remove_last_status();
};
