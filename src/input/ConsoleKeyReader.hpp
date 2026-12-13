#pragma once

#include "KeyReader.hpp"

class ConsoleKeyReader : public KeyReader {
public:
	char read_key() override;
};
