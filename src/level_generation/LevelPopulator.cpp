#include "LevelPopulator.hpp"

#include "../common/constants.hpp"

void LevelPopulator::give_random_ability(Robot& robot, std::mt19937& generator) const {
	std::uniform_int_distribution distribution(0, 1);
	const AbilityId ability_id = distribution(generator) == 0 ? AbilityId::kSelfHeal : AbilityId::kTeleport;
	robot.add_ability(ability_factory_.create(ability_id));
}

Level LevelPopulator::populate(const std::string& name, Field field, const LevelSpawnPlan& plan,
		RobotStorage& storage, Robot& player, const unsigned seed) const {
	Level level{name, std::move(field), {}, {}, &player, seed};
	std::mt19937 generator(seed);

	level.field.set_robot(player, plan.player_position);
	level.allies.push_back(&player);

	for (const CellPosition& position : plan.ally_positions) {
		Robot& ally = storage.create_robot(kBasicHp, kBasicDmg, kBasicMp, false);
		level.field.set_robot(ally, position);
		level.allies.push_back(&ally);
	}

	for (const CellPosition& position : plan.enemy_positions) {
		Robot& enemy = storage.create_robot(plan.enemy_base_hp, plan.enemy_base_damage, plan.enemy_base_energy, true);
		enemy.advance_to_level(plan.enemy_rank);
		give_random_ability(enemy, generator);
		level.field.set_robot(enemy, position);
		level.enemies.push_back(&enemy);
	}
	return level;
}
