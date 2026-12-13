#pragma once

#include <optional>
#include <string>
#include <vector>
#include "../common/TextTools.hpp"
#include "../status effects/StatusEffectFactory.hpp"
#include "ParsedLevel.hpp"

class LevelFileParser {
private:
	struct StatusPlacement {
		int column;
		int row;
		StatusType type;
		int line_number;
	};

	struct Header {
		std::string name;
		std::optional<int> enemy_rank;
		std::vector<StatusPlacement> statuses;
	};

	TextTools text_tools_;
	StatusEffectFactory status_factory_;

	[[noreturn]] void fail(const std::string& file_path, int line_number, const std::string& message) const;

	void parse_header_line(const std::string& content, int line_number, const std::string& file_path,
		Header& header) const;
	void parse_status(const std::string& value, int line_number, const std::string& file_path,
		Header& header) const;

	void check_map_size(const std::string& file_path, int first_map_line,
		const std::vector<std::string>& map_rows) const;
	void place_map_symbol(const std::string& file_path, int line_number, char symbol, CellPosition position,
		ParsedLevel& level, std::vector<CellPosition>& arena_positions) const;
	void setup_arena(const std::string& file_path, ParsedLevel& level,
		const std::vector<CellPosition>& arena_positions) const;
	void place_statuses(const std::string& file_path, const Header& header, ParsedLevel& level) const;

	ParsedLevel build_level(const std::string& file_path, const Header& header, int first_map_line,
		const std::vector<std::string>& map_rows) const;

public:
	ParsedLevel parse(const std::string& file_path) const;
};
