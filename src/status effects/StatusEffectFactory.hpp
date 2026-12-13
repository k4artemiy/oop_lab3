#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "StatusEffect.hpp"

class StatusEffectFactory {
private:
	struct Entry {
		StatusType type;
		std::string name;
	};

	std::vector<Entry> entries_ = {
		{StatusType::kSlowdown, "slowdown"},
		{StatusType::kOverload, "overload"},
		{StatusType::kBurning, "burning"},
		{StatusType::kShield, "shield"}
	};

public:
	std::unique_ptr<StatusEffect> create(StatusType type) const;
	std::string get_name(StatusType type) const;
	std::optional<StatusType> find_type_by_name(const std::string& name) const;
	std::vector<StatusType> get_all_types() const;
	std::string get_names_text() const;
};
