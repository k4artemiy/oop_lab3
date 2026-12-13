#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "Ability.hpp"

class AbilityFactory {
private:
	struct Entry {
		AbilityId ability_id;
		std::string name;
	};

	std::vector<Entry> entries_ = {
		{AbilityId::kAreaStrike, "area_strike"},
		{AbilityId::kRangedAttack, "ranged_attack"},
		{AbilityId::kSelfHeal, "self_heal"},
		{AbilityId::kTeleport, "teleport"}
	};

public:
	std::unique_ptr<Ability> create(AbilityId ability_id) const;
	std::string get_name(AbilityId ability_id) const;
	std::optional<AbilityId> find_id_by_name(const std::string& name) const;
};
