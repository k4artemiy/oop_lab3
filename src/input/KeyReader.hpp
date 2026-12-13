#pragma once

class KeyReader {
public:
	virtual ~KeyReader() = default;

	virtual char read_key() = 0;
};
