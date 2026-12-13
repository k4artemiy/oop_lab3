#pragma once

#include <random>
#include <string>
#include "../abilities/AbilityFactory.hpp"
#include "../entities/Robot.hpp"
#include "../entities/RobotStorage.hpp"
#include "../field/Field.hpp"
#include "Level.hpp"
#include "LevelSpawnPlan.hpp"

class LevelPopulator {
private:
	AbilityFactory ability_factory_;

	void give_random_ability(Robot& robot, std::mt19937& generator) const;

public:
	Level populate(const std::string& name, Field field, const LevelSpawnPlan& plan,
		RobotStorage& storage, Robot& player, unsigned seed) const;
};
