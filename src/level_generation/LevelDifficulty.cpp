#include "LevelDifficulty.hpp"

#include <algorithm>
#include <limits>
#include "../common/constants.hpp"

namespace {
	constexpr int kLevelsPerRank = 5;
	constexpr int kHpPerStep = kHpGrowthFactor / kLevelsPerRank;
	constexpr int kDamagePerStep = kDmgGrowthFactor / kLevelsPerRank;
}

LevelDifficulty::LevelDifficulty(const size_t level_index, const Mode mode) {
	if (mode == Mode::kEndless) {
		constexpr int max_steps = (std::numeric_limits<int>::max() / 2 - kBasicHp) / kHpPerStep;
		const int steps = static_cast<int>(std::min<size_t>(level_index, max_steps));
		const int ranks = std::min(steps / kLevelsPerRank, kLevelMax - kLevelStart);
		enemy_rank_ = kLevelStart + ranks;
		extra_steps_ = steps - ranks * kLevelsPerRank;
		energy_bonus_ = steps;
		one_status_threshold_ = std::min(kCellOneStatusChance + steps, kCellOneStatusChanceMax);
		two_status_threshold_ = std::min(kCellTwoStatusChance + steps / 2, kCellTwoStatusChanceMax);
		return;
	}
	const int steps = static_cast<int>(std::min<size_t>(level_index, 1000));

	enemy_rank_ = std::min(kLevelStart + steps * kEnemyRankStep, kLevelMax);
	one_status_threshold_ = std::min(kCellOneStatusChance + steps * kCellOneStatusChanceStep,
		kCellOneStatusChanceMax);
	two_status_threshold_ = std::min(kCellTwoStatusChance + steps * kCellTwoStatusChanceStep,
		kCellTwoStatusChanceMax);
}

void LevelDifficulty::configure_enemies(LevelSpawnPlan& plan) const {
	plan.enemy_rank = enemy_rank_;
	plan.enemy_base_hp = kBasicHp + extra_steps_ * kHpPerStep;
	plan.enemy_base_damage = kBasicDmg + extra_steps_ * kDamagePerStep;
	plan.enemy_base_energy = kBasicMp + energy_bonus_;
}

int LevelDifficulty::get_enemy_rank() const {
	return enemy_rank_;
}

int LevelDifficulty::get_one_status_threshold() const {
	return one_status_threshold_;
}

int LevelDifficulty::get_two_status_threshold() const {
	return two_status_threshold_;
}
