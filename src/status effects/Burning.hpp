#pragma once
#include "StatusEffect.hpp"

class Burning : public StatusEffect {
private:
	int turns_left_ = 0;
	bool expired_ = false;
public:
	std::unique_ptr<StatusEffect> clone() const override;
	std::string get_name() const override;
	StatusType get_type() const override;
	void apply(Robot& robot) override;
	bool tick(Robot& robot) override;
	bool is_expired() const override;
	std::vector<int> get_state() const override;
	void set_state(const std::vector<int>& values) override;

	int get_turns_left_count() const;
};
