#pragma once

#include <istream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "../abilities/AbilityFactory.hpp"
#include "../status effects/StatusEffectFactory.hpp"
#include "GameSnapshot.hpp"
#include "SaveLine.hpp"

class SaveFileReader {
private:
	struct ReadingState {
		GameSnapshot snapshot;
		std::set<std::string> seen_single_records;
		std::map<int, size_t> robot_index_by_id;
		std::map<std::pair<int, int>, size_t> cell_index_by_position;
		bool has_reached_end = false;
	};

	AbilityFactory ability_factory_;
	StatusEffectFactory status_factory_;
	const std::vector<std::string> required_records_ = {"generator", "level_index", "turn", "level_seed", "field", "arena"};

	void require_single(const SaveLine& line, ReadingState& state) const;
	std::vector<int> read_numbers(const SaveLine& line, size_t count_argument_index) const;
	StatusSnapshot read_status(const SaveLine& line, size_t first_argument_index) const;

	void read_generator(const SaveLine& line, ReadingState& state) const;
	void read_cell(const SaveLine& line, ReadingState& state) const;
	void read_cell_status(const SaveLine& line, ReadingState& state) const;
	void read_robot(const SaveLine& line, ReadingState& state) const;
	void read_ability(const SaveLine& line, ReadingState& state) const;
	void read_robot_status(const SaveLine& line, ReadingState& state) const;
	void read_record(const SaveLine& line, ReadingState& state) const;
	void check_header(const SaveLine& line) const;
	void check_all_records_are_present(const std::string& source_name, const ReadingState& state) const;

public:
	GameSnapshot read(std::istream& stream, const std::string& source_name) const;
	GameSnapshot read_file(const std::string& file_path) const;
};
