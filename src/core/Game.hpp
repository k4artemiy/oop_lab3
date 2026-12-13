#pragma once

#include <memory>
#include <type_traits>
#include <utility>

#include "../common/constants.hpp"
#include "../entities/Robot.hpp"
#include "../entities/RobotStorage.hpp"
#include "../input/GameCommand.hpp"
#include "../level_generation/Level.hpp"
#include "../level_generation/LevelGenerator.hpp"
#include "../save/RestoredGame.hpp"
#include "GameProgress.hpp"
#include "GameState.hpp"
#include "LevelController.hpp"
#include "LevelTurnState.hpp"

template <typename LevelGeneratorType>
class Game {
	static_assert(std::is_base_of<LevelGenerator, LevelGeneratorType>::value,
		"The level generator of the game must implement LevelGenerator.");

private:
	LevelGeneratorType level_generator_;
	RobotStorage robot_storage_;
	Robot* player_;
	size_t level_index_ = 0;
	std::unique_ptr<Level> level_;
	std::unique_ptr<LevelController> level_controller_;
	GameState state_ = GameState::kPlaying;

	bool has_next_level() const {
		const std::optional<size_t> level_count = level_generator_.get_level_count();
		return !level_count.has_value() || level_index_ + 1 < *level_count;
	}

	void start_level(const size_t level_index) {
		level_controller_.reset();
		level_.reset();
		robot_storage_.remove_all_except(*player_);
		player_->reset_for_next_level();

		level_ = std::make_unique<Level>(level_generator_.generate_level(robot_storage_, *player_, level_index));
		level_controller_ = std::make_unique<LevelController>(level_->field, level_->allies, level_->enemies,
			*level_->player, level_->seed);
		level_index_ = level_index;
		state_ = GameState::kPlaying;
	}

	void update_state() {
		if (state_ != GameState::kPlaying) {
			return;
		}

		switch (level_controller_->get_outcome()) {
			case LevelOutcome::kDefeat:
				state_ = GameState::kLost;
				break;
			case LevelOutcome::kVictory:
				state_ = has_next_level() ? GameState::kLevelCompleted : GameState::kWon;
				break;
			case LevelOutcome::kInProgress:
				break;
		}
	}

public:
	explicit Game(LevelGeneratorType level_generator)
		: level_generator_(std::move(level_generator)),
		player_(&robot_storage_.create_robot(kBasicHp, kBasicDmg, kBasicMp, false))
	{
		player_->set_player();
		player_->set_pending_abil();
		start_level(0);
	}

	Game(LevelGeneratorType level_generator, RestoredGame restored)
		: level_generator_(std::move(level_generator)),
		robot_storage_(std::move(restored.storage)),
		player_(restored.level->player),
		level_index_(restored.level_index),
		level_(std::move(restored.level))
	{
		level_controller_ = std::make_unique<LevelController>(level_->field, level_->allies, level_->enemies,
			*level_->player, level_->seed);
		level_controller_->restore_turn_state(restored.turn_state);
		level_generator_.restore_seed(level_->seed - static_cast<unsigned>(level_index_) * kLevelSeedStep);
	}

	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	void handle_command(const GameCommand command) {
		switch (state_) {
			case GameState::kPlaying:
				level_controller_->handle_player_command(command);
				update_state();
				break;
			case GameState::kLevelCompleted:
				if (command == GameCommand::kConfirm) {
					start_level(level_index_ + 1);
				}
				break;
			case GameState::kWon:
			case GameState::kLost:
				break;
		}
	}

	void advance_bots() {
		if (state_ != GameState::kPlaying) {
			return;
		}
		level_controller_->advance_bots();
		update_state();
	}

	bool is_waiting_for_player() const {
		return state_ == GameState::kLevelCompleted ||
			(state_ == GameState::kPlaying && level_controller_->is_player_turn());
	}

	bool is_finished() const {
		return state_ == GameState::kWon || state_ == GameState::kLost;
	}

	bool can_be_saved() const {
		return state_ == GameState::kPlaying && level_controller_->is_player_turn();
	}

	const LevelGenerator& get_level_generator() const {
		return level_generator_;
	}

	const Level& get_level() const {
		return *level_;
	}

	size_t get_level_index() const {
		return level_index_;
	}

	LevelTurnState get_turn_state() const {
		return level_controller_->get_turn_state();
	}

	GameState get_state() const {
		return state_;
	}

	const LevelController& get_level_controller() const {
		return *level_controller_;
	}

	GameProgress get_progress() const {
		return GameProgress(state_, level_index_ + 1, level_generator_.get_level_count(), level_->name);
	}
};
