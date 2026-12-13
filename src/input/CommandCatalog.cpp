#include "CommandCatalog.hpp"

#include <stdexcept>

CommandCatalog::CommandCatalog()
	: entries_{
		{GameCommand::kMoveUp, "move_up", 'W'},
		{GameCommand::kMoveDown, "move_down", 'S'},
		{GameCommand::kMoveLeft, "move_left", 'A'},
		{GameCommand::kMoveRight, "move_right", 'D'},
		{GameCommand::kSkipTurn, "skip_turn", 'X'},
		{GameCommand::kOpenAbilityMenu, "open_ability_menu", 'K'},
		{GameCommand::kOption1, "option_1", '1'},
		{GameCommand::kOption2, "option_2", '2'},
		{GameCommand::kOption3, "option_3", '3'},
		{GameCommand::kOption4, "option_4", '4'},
		{GameCommand::kConfirm, "confirm", 'E'},
		{GameCommand::kCancel, "cancel", 'Q'},
		{GameCommand::kCycleDisplayMode, "cycle_display_mode", 'L'},
		{GameCommand::kSaveGame, "save_game", 'O'},
		{GameCommand::kLoadGame, "load_game", 'P'},
		{GameCommand::kExitToMenu, "exit_to_menu", 'M'}
	}
{}

const CommandCatalog::Entry& CommandCatalog::find_entry(const GameCommand command) const {
	for (const Entry& entry : entries_) {
		if (entry.command == command) {
			return entry;
		}
	}
	throw std::logic_error("Error: Command is missing in the command catalog.");
}

std::vector<GameCommand> CommandCatalog::get_all_commands() const {
	std::vector<GameCommand> commands;
	for (const Entry& entry : entries_) {
		commands.push_back(entry.command);
	}
	return commands;
}

const std::string& CommandCatalog::get_name(const GameCommand command) const {
	return find_entry(command).name;
}

char CommandCatalog::get_default_key(const GameCommand command) const {
	return find_entry(command).default_key;
}

std::optional<GameCommand> CommandCatalog::find_by_name(const std::string& name) const {
	for (const Entry& entry : entries_) {
		if (entry.name == name) {
			return entry.command;
		}
	}
	return std::nullopt;
}
