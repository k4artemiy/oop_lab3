#include "SaveFileReader.hpp"

#include <fstream>
#include <stdexcept>

#include "../common/constants.hpp"

void SaveFileReader::require_single(const SaveLine& line, ReadingState& state) const {
	if (!state.seen_single_records.insert(line.get_keyword()).second) {
		line.fail("'" + line.get_keyword() + "' is written twice.");
	}
}

std::vector<int> SaveFileReader::read_numbers(const SaveLine& line, const size_t count_argument_index) const {
	const int count = line.get_int(count_argument_index, "the count of numbers");
	if (count < 0 || line.get_argument_count() != count_argument_index + 1 + static_cast<size_t>(count)) {
		line.fail("the count of numbers does not match the numbers on the line.");
	}

	std::vector<int> values;
	for (int i = 0; i < count; i++) {
		values.push_back(line.get_int(count_argument_index + 1 + static_cast<size_t>(i), "a status number"));
	}
	return values;
}

StatusSnapshot SaveFileReader::read_status(const SaveLine& line, const size_t first_argument_index) const {
	const std::optional<StatusType> type = status_factory_.find_type_by_name(line.get_word(first_argument_index));
	if (!type.has_value()) {
		line.fail("unknown status '" + line.get_word(first_argument_index) + "'.");
	}
	return {*type, read_numbers(line, first_argument_index + 1)};
}

void SaveFileReader::check_header(const SaveLine& line) const {
	if (line.get_keyword() != "OOP_SAVE") {
		line.fail("this is not a save file of the game (the first line must be 'OOP_SAVE " +
			std::to_string(kSaveFormatVersion) + "').");
	}
	line.require_argument_count(1);
	if (line.get_int(0, "the format version") != kSaveFormatVersion) {
		line.fail("the save has another format version, this game reads version " +
			std::to_string(kSaveFormatVersion) + ".");
	}
}

void SaveFileReader::read_generator(const SaveLine& line, ReadingState& state) const {
	require_single(line, state);
	line.require_argument_count(2);

	GeneratorInfo& info = state.snapshot.generator;
	info.kind = line.get_word(0);
	if (line.get_word(1) == "endless") {
		info.level_count = std::nullopt;
		return;
	}
	const int level_count = line.get_int(1, "the level count");
	if (level_count < 1) {
		line.fail("the level count must be positive.");
	}
	info.level_count = static_cast<size_t>(level_count);
}

void SaveFileReader::read_cell(const SaveLine& line, ReadingState& state) const {
	line.require_argument_count(5);
	const int x = line.get_int(0, "the cell x");
	const int y = line.get_int(1, "the cell y");

	if (line.get_word(2) != "wall" && line.get_word(2) != "open") {
		line.fail("a cell must be 'wall' or 'open', but it is '" + line.get_word(2) + "'.");
	}

	CellSnapshot cell;
	cell.position = {x, y};
	cell.is_passable = line.get_word(2) == "open";
	cell.move_cost = line.get_int(3, "the move cost");
	cell.is_discovered = line.get_flag(4, "the discovered flag");

	if (!state.cell_index_by_position.insert({{x, y}, state.snapshot.level.cells.size()}).second) {
		line.fail("the cell (" + std::to_string(x) + ", " + std::to_string(y) + ") is written twice.");
	}
	state.snapshot.level.cells.push_back(cell);
}

void SaveFileReader::read_cell_status(const SaveLine& line, ReadingState& state) const {
	const int x = line.get_int(0, "the cell x");
	const int y = line.get_int(1, "the cell y");

	const auto found_cell = state.cell_index_by_position.find({x, y});
	if (found_cell == state.cell_index_by_position.end()) {
		line.fail("there is no 'cell' line for (" + std::to_string(x) + ", " + std::to_string(y) + ") before this line.");
	}
	state.snapshot.level.cells[found_cell->second].statuses.push_back(read_status(line, 2));
}

void SaveFileReader::read_robot(const SaveLine& line, ReadingState& state) const {
	line.require_argument_count(17);

	if (line.get_word(1) != "ally" && line.get_word(1) != "enemy") {
		line.fail("a robot must be 'ally' or 'enemy', but it is '" + line.get_word(1) + "'.");
	}

	RobotSnapshot robot;
	RobotState& robot_state = robot.state;
	robot_state.id = line.get_int(0, "the robot id");
	robot_state.is_enemy = line.get_word(1) == "enemy";
	robot_state.is_player = line.get_flag(2, "the player flag");
	robot_state.hp = line.get_int(3, "hp");
	robot_state.max_hp = line.get_int(4, "max hp");
	robot_state.damage = line.get_int(5, "damage");
	robot_state.mp = line.get_int(6, "mp");
	robot_state.max_mp = line.get_int(7, "max mp");
	robot_state.xp = line.get_int(8, "xp");
	robot_state.xp_for_level_up = line.get_int(9, "xp for the next rank");
	robot_state.level = line.get_int(10, "the rank");
	robot_state.speed = line.get_int(11, "speed");
	robot_state.speed_points = line.get_int(12, "speed points");
	robot_state.vision_radius = line.get_int(13, "the vision radius");
	robot_state.has_pending_ability = line.get_flag(14, "the pending ability flag");
	robot.position = {line.get_int(15, "the robot x"), line.get_int(16, "the robot y")};

	if (!state.robot_index_by_id.insert({robot_state.id, state.snapshot.level.robots.size()}).second) {
		line.fail("the robot " + std::to_string(robot_state.id) + " is written twice.");
	}
	state.snapshot.level.robots.push_back(robot);
}

void SaveFileReader::read_ability(const SaveLine& line, ReadingState& state) const {
	line.require_argument_count(3);
	const int robot_id = line.get_int(0, "the robot id");

	const auto found_robot = state.robot_index_by_id.find(robot_id);
	if (found_robot == state.robot_index_by_id.end()) {
		line.fail("there is no 'robot' line for the robot " + std::to_string(robot_id) + " before this line.");
	}
	const std::optional<AbilityId> ability_id = ability_factory_.find_id_by_name(line.get_word(1));
	if (!ability_id.has_value()) {
		line.fail("unknown ability '" + line.get_word(1) + "'.");
	}
	state.snapshot.level.robots[found_robot->second].abilities.push_back(
		{*ability_id, line.get_int(2, "the upgrade count")});
}

void SaveFileReader::read_robot_status(const SaveLine& line, ReadingState& state) const {
	const int robot_id = line.get_int(0, "the robot id");

	const auto found_robot = state.robot_index_by_id.find(robot_id);
	if (found_robot == state.robot_index_by_id.end()) {
		line.fail("there is no 'robot' line for the robot " + std::to_string(robot_id) + " before this line.");
	}
	state.snapshot.level.robots[found_robot->second].statuses.push_back(read_status(line, 1));
}

void SaveFileReader::read_record(const SaveLine& line, ReadingState& state) const {
	const std::string& keyword = line.get_keyword();
	GameSnapshot& snapshot = state.snapshot;

	if (keyword == "generator") {
		read_generator(line, state);
	} else if (keyword == "level_index") {
		require_single(line, state);
		line.require_argument_count(1);
		const int level_index = line.get_int(0, "the level number");
		if (level_index < 0) {
			line.fail("the level number can not be negative.");
		}
		snapshot.level_index = static_cast<size_t>(level_index);
	} else if (keyword == "turn") {
		require_single(line, state);
		line.require_argument_count(2);
		snapshot.turn_state.current_turn = line.get_int(0, "the turn number");
		snapshot.turn_state.is_player_movement_blocked = line.get_flag(1, "the movement blocked flag");
	} else if (keyword == "input") {
		require_single(line, state);
		if (line.get_argument_count() == 1 && line.get_word(0) == "menu") {
			snapshot.turn_state.ability_menu_open = true;
		} else if (line.get_argument_count() == 4 && line.get_word(0) == "target") {
			snapshot.turn_state.ability_index = line.get_unsigned(1, "ability index");
			snapshot.turn_state.cursor = CellPosition{line.get_int(2, "cursor x"), line.get_int(3, "cursor y")};
		} else {
			line.fail("expected input menu or input target <index> <x> <y>.");
		}
	} else if (keyword == "level_name") {
		require_single(line, state);
		snapshot.level.name = line.get_text_after_keyword();
	} else if (keyword == "level_seed") {
		require_single(line, state);
		line.require_argument_count(1);
		snapshot.level.seed = line.get_unsigned(0, "the level seed");
	} else if (keyword == "field") {
		require_single(line, state);
		line.require_argument_count(2);
		snapshot.level.width = line.get_int(0, "the field width");
		snapshot.level.height = line.get_int(1, "the field height");
	} else if (keyword == "arena") {
		require_single(line, state);
		line.require_argument_count(2);
		snapshot.level.arena_position = {line.get_int(0, "the arena x"), line.get_int(1, "the arena y")};
	} else if (keyword == "cell") {
		read_cell(line, state);
	} else if (keyword == "cell_status") {
		read_cell_status(line, state);
	} else if (keyword == "robot") {
		read_robot(line, state);
	} else if (keyword == "ability") {
		read_ability(line, state);
	} else if (keyword == "status") {
		read_robot_status(line, state);
	} else if (keyword == "end") {
		line.require_argument_count(0);
		state.has_reached_end = true;
	} else {
		line.fail("unknown record '" + keyword + "'.");
	}
}

void SaveFileReader::check_all_records_are_present(const std::string& source_name, const ReadingState& state) const {
	for (const std::string& record : required_records_) {
		if (state.seen_single_records.count(record) == 0) {
			throw std::runtime_error("Save file '" + source_name + "': the save is incomplete, '" + record +
				"' is missing.");
		}
	}
	if (!state.has_reached_end) {
		throw std::runtime_error("Save file '" + source_name +
			"': the save is incomplete, the 'end' line is missing (the file may be cut).");
	}
}

GameSnapshot SaveFileReader::read(std::istream& stream, const std::string& source_name) const {
	ReadingState state;
	bool is_header_read = false;
	std::string text;
	int line_number = 0;

	while (std::getline(stream, text)) {
		line_number++;
		const SaveLine line(source_name, line_number, text);
		if (line.get_keyword().empty()) {
			continue;
		}
		if (!is_header_read) {
			check_header(line);
			is_header_read = true;
			continue;
		}
		if (state.has_reached_end) {
			line.fail("there is something after the 'end' line.");
		}
		read_record(line, state);
	}

	if (!is_header_read) {
		throw std::runtime_error("Save file '" + source_name + "' is empty.");
	}
	check_all_records_are_present(source_name, state);
	return state.snapshot;
}

GameSnapshot SaveFileReader::read_file(const std::string& file_path) const {
	std::ifstream file(file_path);
	if (!file.is_open()) {
		throw std::runtime_error("The save file '" + file_path + "' was not found or can't be opened.");
	}
	return read(file, file_path);
}
