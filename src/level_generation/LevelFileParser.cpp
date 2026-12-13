#include "LevelFileParser.hpp"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "../common/constants.hpp"

void LevelFileParser::fail(const std::string& file_path, const int line_number, const std::string& message) const {
	std::string text = "Level file '" + file_path + "'";
	if (line_number > 0) {
		text += ", line " + std::to_string(line_number);
	}
	throw std::runtime_error(text + ": " + message);
}

void LevelFileParser::parse_status(const std::string& value, const int line_number, const std::string& file_path,
		Header& header) const {
	std::istringstream stream(value);
	int column = 0;
	int row = 0;
	std::string type_name;
	std::string extra;

	if (!(stream >> column >> row >> type_name) || (stream >> extra)) {
		fail(file_path, line_number, "expected 'status: <column> <row> <type>'.");
	}

	const std::optional<StatusType> type = status_factory_.find_type_by_name(text_tools_.to_lower(type_name));
	if (!type.has_value()) {
		fail(file_path, line_number, "unknown status '" + type_name + "', use: " +
			status_factory_.get_names_text() + ".");
	}
	header.statuses.push_back({column, row, *type, line_number});
}

void LevelFileParser::parse_header_line(const std::string& content, const int line_number,
		const std::string& file_path, Header& header) const {
	const size_t colon_position = content.find(':');
	if (colon_position == std::string::npos) {
		fail(file_path, line_number, "expected 'key: value'.");
	}

	const std::string key = text_tools_.to_lower(text_tools_.trim(content.substr(0, colon_position)));
	const std::string value = text_tools_.trim(content.substr(colon_position + 1));

	if (key == "name") {
		if (value.empty()) {
			fail(file_path, line_number, "the level name is empty.");
		}
		if (!header.name.empty()) {
			fail(file_path, line_number, "the level name is given twice.");
		}
		header.name = value;
	} else if (key == "enemy_rank") {
		if (header.enemy_rank.has_value()) {
			fail(file_path, line_number, key + " is given twice.");
		}
		const std::optional<int> rank = text_tools_.parse_integer(value);
		if (!rank.has_value() || *rank < kLevelStart || *rank > kLevelMax) {
			fail(file_path, line_number, key + " must be a number from " + std::to_string(kLevelStart) +
				" to " + std::to_string(kLevelMax) + ".");
		}
		header.enemy_rank = *rank;
	} else if (key == "status") {
		parse_status(value, line_number, file_path, header);
	} else {
		fail(file_path, line_number, "unknown header '" + key + "'.");
	}
}

void LevelFileParser::check_map_size(const std::string& file_path, const int first_map_line,
		const std::vector<std::string>& map_rows) const {
	if (map_rows.empty()) {
		fail(file_path, 0, "the map is empty.");
	}

	const size_t width = map_rows[0].size();
	for (size_t i = 0; i < map_rows.size(); i++) {
		if (map_rows[i].size() != width) {
			fail(file_path, first_map_line + static_cast<int>(i), "the row has " +
				std::to_string(map_rows[i].size()) + " symbols, but the first row has " +
				std::to_string(width) + ".");
		}
	}

	const int width_in_cells = static_cast<int>(width);
	const int height_in_cells = static_cast<int>(map_rows.size());
	if (width_in_cells < kMinWidth || width_in_cells > kMaxWidth ||
			height_in_cells < kMinHeight || height_in_cells > kMaxHeight) {
		fail(file_path, 0, "the map is " + std::to_string(width_in_cells) + "x" +
			std::to_string(height_in_cells) + ", but the width must be from " + std::to_string(kMinWidth) +
			" to " + std::to_string(kMaxWidth) + " and the height from " + std::to_string(kMinHeight) +
			" to " + std::to_string(kMaxHeight) + ".");
	}
}

void LevelFileParser::place_map_symbol(const std::string& file_path, const int line_number, const char symbol,
		const CellPosition position, ParsedLevel& level, std::vector<CellPosition>& arena_positions) const {
	switch (symbol) {
		case '#':
			level.field.set_wall(position);
			return;
		case '.':
			return;
		case 'P':
			level.spawn_plan.player_position = position;
			return;
		case 'A':
			level.spawn_plan.ally_positions.push_back(position);
			return;
		case 'E':
			level.spawn_plan.enemy_positions.push_back(position);
			return;
		case '*':
			arena_positions.push_back(position);
			return;
		default:
			break;
	}

	if (std::isdigit(static_cast<unsigned char>(symbol))) {
		const int move_cost = symbol - '0';
		if (move_cost == 1) {
			fail(file_path, line_number, "a cell with cost 1 is written as '.'.");
		}
		if (move_cost < kMinMoveCost || move_cost > kMaxMoveCost) {
			fail(file_path, line_number, std::string("cost '") + symbol + "' is not allowed, use from " +
				std::to_string(kMinMoveCost) + " to " + std::to_string(kMaxMoveCost) + ".");
		}
		level.field.set_cell_move_cost(position, move_cost);
		return;
	}
	fail(file_path, line_number, std::string("unknown map symbol '") + symbol + "'.");
}

void LevelFileParser::setup_arena(const std::string& file_path, ParsedLevel& level,
		const std::vector<CellPosition>& arena_positions) const {
	if (arena_positions.size() > 1) {
		fail(file_path, 0, "the map has more than one arena '*'.");
	}

	CellPosition arena_position = {level.field.get_width() / 2, level.field.get_height() / 2};
	if (!arena_positions.empty()) {
		arena_position = arena_positions[0];
	} else if (!level.field.get_cell(arena_position).is_passable()) {
		fail(file_path, 0, "the arena is not marked and the cell in the center of the map is a wall, "
			"mark the arena with '*'.");
	}
	level.field.set_arena(arena_position);
}

void LevelFileParser::place_statuses(const std::string& file_path, const Header& header, ParsedLevel& level) const {
	for (const StatusPlacement& placement : header.statuses) {
		const int width = level.field.get_width();
		const int height = level.field.get_height();
		if (placement.column < 0 || placement.column >= width || placement.row < 0 || placement.row >= height) {
			fail(file_path, placement.line_number, "the status is outside of the map.");
		}

		const CellPosition position = {placement.column, height - 1 - placement.row};
		Cell& cell = level.field.get_cell(position);
		if (!cell.is_passable()) {
			fail(file_path, placement.line_number, "the status is on a wall.");
		}
		if (cell.get_status_count() >= static_cast<size_t>(kMaxStatusPerCell)) {
			fail(file_path, placement.line_number, "a cell can have only " +
				std::to_string(kMaxStatusPerCell) + " statuses.");
		}
		cell.add_status(status_factory_.create(placement.type));
	}
}

ParsedLevel LevelFileParser::build_level(const std::string& file_path, const Header& header,
		const int first_map_line, const std::vector<std::string>& map_rows) const {
	if (header.name.empty()) {
		fail(file_path, 0, "the level name is missing, add 'name: <level name>'.");
	}
	check_map_size(file_path, first_map_line, map_rows);

	const int width = static_cast<int>(map_rows[0].size());
	const int height = static_cast<int>(map_rows.size());
	ParsedLevel level{header.name, Field(width, height), LevelSpawnPlan()};
	level.spawn_plan.enemy_rank = header.enemy_rank.value_or(kLevelStart);

	std::vector<CellPosition> arena_positions;
	std::vector<CellPosition> player_positions;
	for (int row = 0; row < height; row++) {
		for (int column = 0; column < width; column++) {
			const char symbol = map_rows[row][column];
			const CellPosition position = {column, height - 1 - row};
			if (symbol == 'P') {
				player_positions.push_back(position);
			}
			place_map_symbol(file_path, first_map_line + row, symbol, position, level, arena_positions);
		}
	}

	if (player_positions.size() != 1) {
		fail(file_path, 0, player_positions.empty() ? "the map has no player 'P'." :
			"the map has more than one player 'P'.");
	}
	if (level.spawn_plan.enemy_positions.empty()) {
		fail(file_path, 0, "the map has no enemy 'E'.");
	}

	setup_arena(file_path, level, arena_positions);
	place_statuses(file_path, header, level);
	return level;
}

ParsedLevel LevelFileParser::parse(const std::string& file_path) const {
	std::ifstream file(file_path);
	if (!file.is_open()) {
		throw std::runtime_error("Can't open the level file '" + file_path + "'.");
	}

	Header header;
	std::vector<std::string> map_rows;
	int first_map_line = 0;
	bool is_in_map = false;

	std::string line;
	int line_number = 0;
	while (std::getline(file, line)) {
		line_number++;
		if (line_number == 1) {
			text_tools_.remove_byte_order_mark(line);
		}

		const std::string content = text_tools_.trim(line);
		if (is_in_map) {
			map_rows.push_back(content);
		} else if (content.empty() || content.front() == '#') {
			continue;
		} else if (text_tools_.to_lower(content) == "map:") {
			is_in_map = true;
			first_map_line = line_number + 1;
		} else {
			parse_header_line(content, line_number, file_path, header);
		}
	}

	if (!is_in_map) {
		fail(file_path, 0, "the 'map:' section is missing.");
	}
	while (!map_rows.empty() && map_rows.back().empty()) {
		map_rows.pop_back();
	}
	return build_level(file_path, header, first_map_line, map_rows);
}
