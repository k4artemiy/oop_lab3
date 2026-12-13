#include "TextTools.hpp"

#include <algorithm>
#include <cctype>

std::string TextTools::trim(const std::string& text) const {
	const char* whitespace = " \t\r\n";
	const size_t first = text.find_first_not_of(whitespace);
	if (first == std::string::npos) {
		return "";
	}
	const size_t last = text.find_last_not_of(whitespace);
	return text.substr(first, last - first + 1);
}

std::string TextTools::to_lower(const std::string& text) const {
	std::string result = text;
	std::transform(result.begin(), result.end(), result.begin(),
		[](unsigned char symbol) { return static_cast<char>(std::tolower(symbol)); });
	return result;
}

void TextTools::remove_byte_order_mark(std::string& line) const {
	const std::string byte_order_mark = "\xEF\xBB\xBF";
	if (line.compare(0, byte_order_mark.size(), byte_order_mark) == 0) {
		line.erase(0, byte_order_mark.size());
	}
}

std::optional<int> TextTools::parse_integer(const std::string& text) const {
	if (text.empty()) {
		return std::nullopt;
	}
	try {
		size_t parsed_length = 0;
		const int value = std::stoi(text, &parsed_length);
		if (parsed_length != text.size()) {
			return std::nullopt;
		}
		return value;
	} catch (const std::exception&) {
		return std::nullopt;
	}
}
