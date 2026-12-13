#pragma once

#include <string>
#include <vector>

class SaveLine {
private:
	std::string file_path_;
	int line_number_;
	std::string keyword_;
	std::string text_after_keyword_;
	std::vector<std::string> words_;

public:
	SaveLine(std::string file_path, int line_number, const std::string& text);

	const std::string& get_keyword() const;
	size_t get_argument_count() const;
	void require_argument_count(size_t expected_count) const;
	int get_int(size_t argument_index, const std::string& what) const;
	unsigned get_unsigned(size_t argument_index, const std::string& what) const;
	bool get_flag(size_t argument_index, const std::string& what) const;
	const std::string& get_word(size_t argument_index) const;
	const std::string& get_text_after_keyword() const;

	[[noreturn]] void fail(const std::string& message) const;
};
