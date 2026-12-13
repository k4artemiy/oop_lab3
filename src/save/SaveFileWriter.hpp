#pragma once

#include <string>
#include "../abilities/AbilityFactory.hpp"
#include "../status effects/StatusEffectFactory.hpp"
#include "GameSnapshot.hpp"

class SaveFileWriter {
private:
	AbilityFactory ability_factory_;
	StatusEffectFactory status_factory_;

	std::string format_numbers(const std::vector<int>& values) const;
	std::string format_status(const StatusSnapshot& status) const;
	std::string format_robot(const RobotSnapshot& robot) const;

public:
	std::string to_text(const GameSnapshot& snapshot) const;

	void write_to_file(const GameSnapshot& snapshot, const std::string& file_path) const;
};
