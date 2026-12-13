#include "MainMenu.hpp"

MainMenu::MainMenu(Renderer& renderer, CommandReader& command_reader)
	: renderer_(renderer),
	command_reader_(command_reader)
{}

MenuChoice MainMenu::choose(const std::vector<std::string>& messages, const std::string& mode) {
	while (true) {
		renderer_.render_main_menu(command_reader_.get_key_bindings(), mode);
		if (!messages.empty()) {
			renderer_.render_notice(messages);
		}

		const std::optional<GameCommand> command = command_reader_.read_command();
		if (!command.has_value()) {
			continue;
		}

		switch (*command) {
			case GameCommand::kOption1:
				return MenuChoice::kNewGame;
			case GameCommand::kOption2:
				return MenuChoice::kLoadGame;
			case GameCommand::kOption3:
				return MenuChoice::kExit;
			default:
				break;
		}
	}
}
