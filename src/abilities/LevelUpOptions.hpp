#pragma once

#include <string>
#include <vector>
#include "Ability.hpp"

class Robot;

class LevelUpOptions {
public:
	enum class Kind {
		kLearnNew,
		kUpgrade
	};

	struct Option {
		Kind kind;
		AbilityId ability_id;
		size_t ability_index;
		std::string ability_name;
	};

private:
	std::vector<Option> options_;

public:
	explicit LevelUpOptions(const Robot& robot);

	size_t get_option_count() const;
	const Option& get_option(size_t option_index) const;
};
