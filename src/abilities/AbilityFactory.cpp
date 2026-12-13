#include "AbilityFactory.hpp"

#include <stdexcept>
#include "AreaStrike.hpp"
#include "RangedAttack.hpp"
#include "SelfHeal.hpp"
#include "Teleport.hpp"

std::unique_ptr<Ability> AbilityFactory::create(const AbilityId ability_id) const {
	switch (ability_id) {
		case AbilityId::kAreaStrike:
			return std::make_unique<AreaStrike>();
		case AbilityId::kRangedAttack:
			return std::make_unique<RangedAttack>();
		case AbilityId::kSelfHeal:
			return std::make_unique<SelfHeal>();
		case AbilityId::kTeleport:
			return std::make_unique<Teleport>();
	}
	throw std::invalid_argument("Error: Unknown ability id.");
}

std::string AbilityFactory::get_name(const AbilityId ability_id) const {
	for (const Entry& entry : entries_) {
		if (entry.ability_id == ability_id) {
			return entry.name;
		}
	}
	throw std::invalid_argument("Error: Unknown ability id.");
}

std::optional<AbilityId> AbilityFactory::find_id_by_name(const std::string& name) const {
	for (const Entry& entry : entries_) {
		if (entry.name == name) {
			return entry.ability_id;
		}
	}
	return std::nullopt;
}
