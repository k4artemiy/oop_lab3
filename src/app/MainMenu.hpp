#pragma once

#include <string>
#include <vector>
#include "../output/Renderer.hpp"
#include "../input/CommandReader.hpp"
#include "MenuChoice.hpp"

class MainMenu {
private:
	Renderer& renderer_;
	CommandReader& command_reader_;

public:
	MainMenu(Renderer& renderer, CommandReader& command_reader);

	MenuChoice choose(const std::vector<std::string>& messages, const std::string& mode = "");
};
