#pragma once
#include "../common/constants.hpp"
#include "Ability.hpp"

class Teleport : public Ability {
private:
	int radius_ = kTeleportRad;
	int upgrade_count_ = 0;
	int mp_cost_ = kTeleportCost;
public:
	std::string get_name() const override;
	int get_mp_cost() const override;
	void upgrade() override;
	AbilityId get_type() const override { return AbilityId::kTeleport; }
	int get_upgrade_count() const override { return upgrade_count_; }
	bool needs_target() const override { return true; }
	AbilityResult apply(Robot &robot, Field &field, int robot_x, int robot_y,
		int target_x, int target_y) const override;
};
