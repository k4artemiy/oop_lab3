#pragma once

#include <cstddef>
#include <optional>
#include <string>

struct GeneratorInfo {
	std::string kind;
	std::optional<size_t> level_count;
};
