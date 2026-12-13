#pragma once
#include <memory>
#include <string>
#include <vector>

class Robot;
class Field;

enum class StatusType {
	kSlowdown = 1,
	kOverload,
	kBurning,
	kShield
};

class StatusEffect {
public:
	virtual ~StatusEffect() = default;

	virtual std::unique_ptr<StatusEffect> clone() const = 0;
	virtual std::string get_name() const = 0;
	virtual StatusType get_type() const = 0;

	virtual void apply(Robot& robot) = 0;
	virtual bool tick(Robot& robot) = 0;
	virtual bool is_expired() const = 0;

	virtual std::vector<int> get_state() const = 0;
	virtual void set_state(const std::vector<int>& values) = 0;
};
