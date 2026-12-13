#include "StatusEffectFactory.hpp"

#include <stdexcept>
#include "../common/constants.hpp"
#include "Burning.hpp"
#include "Overload.hpp"
#include "Shield.hpp"
#include "Slowdown.hpp"

std::unique_ptr<StatusEffect> StatusEffectFactory::create(const StatusType type) const {
	switch (type) {
		case StatusType::kSlowdown:
			return std::make_unique<Slowdown>();
		case StatusType::kOverload:
			return std::make_unique<Overload>();
		case StatusType::kBurning:
			return std::make_unique<Burning>();
		case StatusType::kShield:
			return std::make_unique<Shield>(kShieldAmount);
	}
	throw std::invalid_argument("Error: Unknown status type.");
}

std::optional<StatusType> StatusEffectFactory::find_type_by_name(const std::string& name) const {
	for (const Entry& entry : entries_) {
		if (entry.name == name) {
			return entry.type;
		}
	}
	return std::nullopt;
}

std::vector<StatusType> StatusEffectFactory::get_all_types() const {
	std::vector<StatusType> types;
	for (const Entry& entry : entries_) {
		types.push_back(entry.type);
	}
	return types;
}

std::string StatusEffectFactory::get_names_text() const {
	std::string text;
	for (const Entry& entry : entries_) {
		text += (text.empty() ? "" : ", ") + entry.name;
	}
	return text;
}

std::string StatusEffectFactory::get_name(const StatusType type) const {
	for (const Entry& entry : entries_) {
		if (entry.type == type) {
			return entry.name;
		}
	}
	throw std::invalid_argument("Error: Unknown status type.");
}
