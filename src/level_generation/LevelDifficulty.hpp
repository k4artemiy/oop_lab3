#pragma once

#include <cstddef>
#include "LevelSpawnPlan.hpp"

class LevelDifficulty {
private:
	int enemy_rank_;
	int one_status_threshold_;
	int two_status_threshold_;
	int extra_steps_ = 0;
	int energy_bonus_ = 0;

public:
	enum class Mode { kCampaign, kEndless };
	explicit LevelDifficulty(size_t level_index, Mode mode = Mode::kCampaign);
	void configure_enemies(LevelSpawnPlan& plan) const;

	int get_enemy_rank() const;
	int get_one_status_threshold() const;
	int get_two_status_threshold() const;
};
