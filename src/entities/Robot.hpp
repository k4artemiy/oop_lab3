#pragma once

#include <vector>
#include <memory>
#include "../movement/ActionResult.hpp"
#include "../abilities/Ability.hpp"
#include "../status effects/StatusEffect.hpp"
#include "RobotState.hpp"

class Robot {
private:
	int id_;
	int hp_;
	int max_hp_;
	int dmg_;
	int mp_;
	int max_mp_;
	int xp_;
	int xp_for_level_up_;
	int level_;
	int speed_;
	int speed_points_;
	int visibility_radius_;
	bool is_enemy_;
	bool is_alive_;
	bool is_player_;

	std::vector<std::unique_ptr<Ability>> abilities_;
	bool pending_abil_ = false;

	std::vector<std::unique_ptr<StatusEffect>> statuses_;

	void level_up();

public:
	Robot(int id, int max_hp, int dmg, int max_mp, bool is_enemy);
	explicit Robot(const RobotState& state);
	~Robot() = default;

	int get_id() const;
	int get_level() const;
	int get_hp() const;
	int get_max_hp() const;
	int get_mp() const;
	int get_max_mp() const;
	int get_dmg() const;
	int get_speed_points() const;
	int get_vision_radius() const;
	bool is_enemy() const;
	bool is_alive() const;
	bool is_player() const;

	void set_player();
	void take_damage(int amount);
	void reduce_speed_points(int amount);
	void restore_speed_points();
	void reduce_mp(int amount);
	void restore_mp();
	void heal(int amount);
	int get_xp() const;
	RobotState get_state() const;
	void add_xp(int amount);
	void advance_to_level(int target_level);
	void reset_for_next_level();

	void add_ability(std::unique_ptr<Ability> ability);
	bool has_ability(const std::string& name) const;
	size_t get_ability_count() const;
	const Ability* get_ability(size_t index) const;

	void upgrade_ability(size_t i);
	bool has_pending_abil() const;
	void set_pending_abil();
	void clear_pending_abil();

	void add_status(std::unique_ptr<StatusEffect> status);
	void add_restored_status(std::unique_ptr<StatusEffect> status);
	bool has_status(StatusType id) const;
	void remove_status(StatusType id);
	void tick_statuses();
	const std::vector<std::unique_ptr<StatusEffect>>& get_statuses() const;

	int get_shield() const;
	int get_slow_count() const;
	int get_burning_count() const;

	ActionResult interact(Robot& target);
};
