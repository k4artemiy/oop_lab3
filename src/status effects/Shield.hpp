#pragma once

#include "../common/constants.hpp"
#include "StatusEffect.hpp"

class Shield : public StatusEffect {
private:
	int amount_ = kShieldAmount;
	int block_ = 0;
	bool expired_ = false;
public:
	explicit Shield(int amount);

	std::unique_ptr<StatusEffect> clone() const override;
	std::string get_name() const override;
	StatusType get_type() const override;
	void apply(Robot& robot) override;
	bool tick(Robot& robot) override;
	bool is_expired() const override;
	std::vector<int> get_state() const override;
	void set_state(const std::vector<int>& values) override;

	void absorb(int& damage);
	int get_block() const;
};
