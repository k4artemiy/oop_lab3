#include "ConsoleKeyReader.hpp"

#include <stdexcept>

#ifdef _WIN32
#include <conio.h>
#else
#include <iostream>
#endif

char ConsoleKeyReader::read_key() {
#ifdef _WIN32
	const int key = _getch();
	constexpr int kFunctionKeyPrefix = 0;
	constexpr int kExtendedKeyPrefix = 224;
	if (key == kFunctionKeyPrefix || key == kExtendedKeyPrefix) {
		_getch();
		return '\0';
	}
	return static_cast<char>(key);
#else
	const int key = std::cin.get();
	if (key == std::char_traits<char>::eof()) {
		throw std::runtime_error("Error: Input stream was closed.");
	}
	return static_cast<char>(key);
#endif
}
