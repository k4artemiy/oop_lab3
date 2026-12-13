#include "SaveLine.hpp"

#include <limits>
#include <sstream>
#include <stdexcept>

#include "../common/TextTools.hpp"

SaveLine::SaveLine(std::string file_path, const int line_number, const std::string& text)
	: file_path_(std::move(file_path)),
	line_number_(line_number)
{
	const TextTools text_tools;
	const std::string trimmed_text = text_tools.trim(text);

	std::istringstream stream(trimmed_text);
	std::string word;
	while (stream >> word) {
		words_.push_back(word);
	}

	if (!words_.empty()) {
		keyword_ = words_[0];
		text_after_keyword_ = text_tools.trim(trimmed_text.substr(words_[0].size()));
	}
}

void SaveLine::fail(const std::string& message) const {
	throw std::runtime_error("Save file '" + file_path_ + "', line " + std::to_string(line_number_) + ": " + message);
}

const std::string& SaveLine::get_keyword() const {
	return keyword_;
}

size_t SaveLine::get_argument_count() const {
	return words_.empty() ? 0 : words_.size() - 1;
}

void SaveLine::require_argument_count(const size_t expected_count) const {
	if (get_argument_count() != expected_count) {
		fail("'" + get_keyword() + "' needs " + std::to_string(expected_count) + " values, but has " +
			std::to_string(get_argument_count()) + ".");
	}
}

const std::string& SaveLine::get_word(const size_t argument_index) const {
	if (argument_index >= get_argument_count()) {
		fail("a value is missing.");
	}
	return words_[argument_index + 1];
}

int SaveLine::get_int(const size_t argument_index, const std::string& what) const {
	const std::optional<int> value = TextTools().parse_integer(get_word(argument_index));
	if (!value.has_value()) {
		fail(what + " must be a whole number, but it is '" + get_word(argument_index) + "'.");
	}
	return *value;
}

unsigned SaveLine::get_unsigned(const size_t argument_index, const std::string& what) const {
	const std::string& word = get_word(argument_index);
	try {
		size_t parsed_length = 0;
		const unsigned long long value = std::stoull(word, &parsed_length);
		if (parsed_length == word.size() && word[0] != '-' && value <= std::numeric_limits<unsigned>::max()) {
			return static_cast<unsigned>(value);
		}
	} catch (const std::exception&) {
	}
	fail(what + " must be a whole number from 0, but it is '" + word + "'.");
}

bool SaveLine::get_flag(const size_t argument_index, const std::string& what) const {
	const std::string& word = get_word(argument_index);
	if (word != "0" && word != "1") {
		fail(what + " must be 0 or 1, but it is '" + word + "'.");
	}
	return word == "1";
}

const std::string& SaveLine::get_text_after_keyword() const {
	return text_after_keyword_;
}
