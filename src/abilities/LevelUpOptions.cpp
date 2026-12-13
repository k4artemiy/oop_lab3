#include "LevelUpOptions.hpp"

#include "../common/constants.hpp"
#include "../entities/Robot.hpp"

LevelUpOptions::LevelUpOptions(const Robot& robot) {
	for (int i = 0; i < kAbilCount; i++) {
		if (!robot.has_ability(kAbilityNames[i])) {
			options_.push_back({Kind::kLearnNew, static_cast<AbilityId>(i + 1), 0, kAbilityNames[i]});
		}
	}

	for (size_t i = 0; i < robot.get_ability_count(); i++) {
		const Ability* ability = robot.get_ability(i);
		options_.push_back({Kind::kUpgrade, ability->get_type(), i, ability->get_name()});
	}
}

size_t LevelUpOptions::get_option_count() const {
	return options_.size();
}

const LevelUpOptions::Option& LevelUpOptions::get_option(const size_t option_index) const {
	return options_.at(option_index);
}
