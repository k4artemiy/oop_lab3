#pragma once
#include "StatusEffect.hpp"

class Slowdown : public StatusEffect {
private:
	int turns_left_ = 0;
	int turns_active_ = 0;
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
};
