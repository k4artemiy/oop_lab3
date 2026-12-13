#pragma  once
#include <string>
#include "AbilityResult.hpp"

class Robot;
class Field;

enum class AbilityId {
	kAreaStrike = 1,
	kRangedAttack,
	kSelfHeal,
	kTeleport
};

class Ability {
public:
	virtual ~Ability() = default;

	virtual std::string get_name() const = 0;
	virtual int get_mp_cost() const = 0;
	virtual AbilityId get_type() const = 0;
	virtual bool needs_target() const = 0;
	virtual int get_upgrade_count() const = 0;
	virtual void upgrade() = 0;
	virtual AbilityResult apply(Robot& robot, Field& field,
		int robot_x = -1, int robot_y = -1,
		int target_x = -1, int target_y = -1) const = 0;
};
