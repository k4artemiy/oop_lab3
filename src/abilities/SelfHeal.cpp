#include "SelfHeal.hpp"
#include "../entities/Robot.hpp"
#include "../status effects/Shield.hpp"

std::string SelfHeal::get_name() const {
	return "Self Heal";
}

int SelfHeal::get_mp_cost() const {
	return mp_cost_;
}

void SelfHeal::upgrade() {
	upgrade_count_++;
	amount_ += kHealFactor;
}

AbilityResult SelfHeal::apply(Robot &robot, Field &field, int robot_x, int robot_y,
	int target_x, int target_y) const {
	int hp_before = robot.get_hp();
	robot.heal(amount_);
	int healed = robot.get_hp() - hp_before;
	int extra = amount_ - healed;

	if (extra > 0) {
		robot.add_status(std::make_unique<Shield>(extra));
	}

	AbilityResult result;
	if (healed > 0) {
		AbilityHit hit;
		hit.target_id = robot.get_id();
		hit.amount = healed;
		hit.is_attack = false;
		hit.target_player = robot.is_player();
		hit.target_killed = false;
		result.hits.push_back(hit);
	}

	return result;
}
