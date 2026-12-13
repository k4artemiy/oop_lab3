#pragma once

#include <optional>
#include <string>

class TextTools {
public:
	std::string trim(const std::string& text) const;
	std::string to_lower(const std::string& text) const;
	void remove_byte_order_mark(std::string& line) const;
	std::optional<int> parse_integer(const std::string& text) const;
};
