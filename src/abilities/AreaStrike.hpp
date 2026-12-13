#pragma once

#include "Ability.hpp"
#include "../common/constants.hpp"

class AreaStrike : public Ability {
private:
	int radius_ = kAreaRad;
	int damage_ = kAreaDmg;
	int upgrade_count_ = 0;
	int mp_cost_ = kAreaCost;

public:
	std::string get_name() const override;
	int get_mp_cost() const override;
	void upgrade() override;
	AbilityId get_type() const override { return AbilityId::kAreaStrike; }
	int get_upgrade_count() const override { return upgrade_count_; }
	bool needs_target() const override { return false; }
	AbilityResult apply(Robot &robot, Field &field, int robot_x, int robot_y,
		int target_x, int target_y) const override;
};
