#include "GameProgress.hpp"

GameProgress::GameProgress(const GameState state, const size_t level_number,
		const std::optional<size_t> level_count, std::string level_name)
	: state_(state),
	level_number_(level_number),
	level_count_(level_count),
	level_name_(std::move(level_name))
{}

GameState GameProgress::get_state() const {
	return state_;
}

size_t GameProgress::get_level_number() const {
	return level_number_;
}

std::optional<size_t> GameProgress::get_level_count() const {
	return level_count_;
}

const std::string& GameProgress::get_level_name() const {
	return level_name_;
}
