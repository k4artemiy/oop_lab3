#pragma once

#include <chrono>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "../common/constants.hpp"
#include "../core/Game.hpp"
#include "../output/Renderer.hpp"
#include "../input/CommandReader.hpp"
#include "ControlSetup.hpp"
#include "../input/KeyReader.hpp"
#include "../save/SaveSystem.hpp"
#include "MainMenu.hpp"

template <typename LevelGeneratorType, typename RendererType = Renderer>
class Application {
public:
	using GeneratorFactory = std::function<LevelGeneratorType()>;
	using GamePointer = std::unique_ptr<Game<LevelGeneratorType>>;

private:
	KeyReader& key_reader_;
	GeneratorFactory generator_factory_;
	std::string save_file_path_;
	std::string controls_file_path_;

	SaveSystem save_system_;
	RendererType renderer_;
	std::vector<std::string> messages_;

	void wait_for_key_press() {
		key_reader_.read_key();
	}

	void show_messages() {
		if (!messages_.empty()) {
			renderer_.render_notice(messages_);
			messages_.clear();
		}
	}

	GamePointer start_new_game() {
		try {
			return std::make_unique<Game<LevelGeneratorType>>(generator_factory_());
		} catch (const std::exception& error) {
			messages_.push_back(std::string("Can't start the game: ") + error.what());
			return nullptr;
		}
	}

	GamePointer load_game() {
		try {
			LevelGeneratorType generator = generator_factory_();
			RestoredGame restored = save_system_.load(save_file_path_, generator);
			auto game = std::make_unique<Game<LevelGeneratorType>>(std::move(generator), std::move(restored));
			messages_.push_back("Game loaded.");
			return game;
		} catch (const std::exception& error) {
			messages_.push_back(std::string("Can't load the game: ") + error.what());
			return nullptr;
		}
	}

	void save_game(const Game<LevelGeneratorType>& game) {
		if (!game.can_be_saved()) {
			messages_.push_back("You can save the game only during your turn.");
			return;
		}

		try {
			save_system_.save(save_file_path_, game.get_level_generator(), game.get_level_index(),
				game.get_level(), game.get_turn_state());
			messages_.push_back("Game saved.");
		} catch (const std::exception& error) {
			messages_.push_back(std::string("Can't save the game: ") + error.what());
		}
	}

	void replace_game_with_saved(GamePointer& game) {
		GamePointer loaded_game = load_game();
		if (loaded_game) {
			game = std::move(loaded_game);
		}
	}

	void play(GamePointer& game, CommandReader& command_reader) {
		while (true) {
			renderer_.render(game->get_level_controller(), game->get_progress(), command_reader.get_key_bindings());
			show_messages();

			if (game->is_finished()) {
				renderer_.render_notice({"", "Press any key to return to the menu..."});
				wait_for_key_press();
				return;
			}

			if (!game->is_waiting_for_player()) {
				std::this_thread::sleep_for(std::chrono::milliseconds(kStepDelayMs));
				game->advance_bots();
				continue;
			}

			const std::optional<GameCommand> command = command_reader.read_command();
			if (!command.has_value()) {
				continue;
			}

			switch (*command) {
				case GameCommand::kExitToMenu:
					return;
				case GameCommand::kCycleDisplayMode:
					renderer_.cycle_display_mode();
					break;
				case GameCommand::kSaveGame:
					save_game(*game);
					break;
				case GameCommand::kLoadGame:
					replace_game_with_saved(game);
					break;
				default:
					try {
						game->handle_command(*command);
					} catch (const std::exception& error) {
						messages_.push_back(std::string("Level error: ") + error.what());
						return;
					}
					break;
			}
		}
	}

public:
	Application(KeyReader& key_reader, GeneratorFactory generator_factory,
		std::string save_file_path = kSaveFilePath, std::string controls_file_path = kControlsFilePath,
		RendererType renderer = RendererType{})
		: key_reader_(key_reader),
		generator_factory_(std::move(generator_factory)),
		save_file_path_(std::move(save_file_path)),
		controls_file_path_(std::move(controls_file_path)),
		renderer_(std::move(renderer))
	{}

	void run() {
		CommandReader command_reader = ControlSetup().create(key_reader_, renderer_, controls_file_path_);
		run(command_reader, "");
	}

	void run(CommandReader& command_reader, const std::string& mode) {
		MainMenu main_menu(renderer_, command_reader);
		if (!renderer_.get_warning().empty()) {
			messages_.push_back(renderer_.get_warning());
		}

		while (true) {
			const MenuChoice choice = main_menu.choose(messages_, mode);
			messages_.clear();
			if (choice == MenuChoice::kExit) {
				return;
			}

			GamePointer game = (choice == MenuChoice::kNewGame) ? start_new_game() : load_game();
			if (game) {
				play(game, command_reader);
			}
		}
	}
};
