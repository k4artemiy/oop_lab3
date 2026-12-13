#pragma once

#include "Application.hpp"
#include "../common/constants.hpp"
#include "../level_generation/FixedLevelGenerator.hpp"
#include "../level_generation/InfiniteLevelGenerator.hpp"
#include "../level_generation/RandomLevelGenerator.hpp"

template<typename RendererType>
class Launcher {
private:
	KeyReader& keys_;
	std::string levels_;
	std::string directory_;

	template<typename Generator, typename Factory>
	void open_mode(CommandReader& commands, const std::string& name, const std::string& save, Factory factory) {
		Application<Generator, RendererType> application(keys_, factory, directory_ + save);
		application.run(commands, name);
	}

public:
	explicit Launcher(KeyReader& keys, std::string levels = kLevelsDirectoryPath, std::string directory = "")
		: keys_(keys), levels_(std::move(levels)), directory_(std::move(directory)) {}

	void run() {
		Renderer menu;
		CommandReader commands = ControlSetup().create(keys_, menu, directory_ + kControlsFilePath);
		while (true) {
			menu.render_modes(commands.get_key_bindings());
			const auto command = commands.read_command();
			if (!command) {
				continue;
			}
			switch (*command) {
				case GameCommand::kOption1:
					open_mode<FixedLevelGenerator>(commands, kFixedModeName, kFixedSaveFilePath,
						[this] { return FixedLevelGenerator(levels_); });
					break;
				case GameCommand::kOption2:
					open_mode<RandomLevelGenerator<kRandomLevelCount>>(commands, kRandomModeName, kSaveFilePath,
						[] { return RandomLevelGenerator<kRandomLevelCount>(kGeneratedWidth, kGeneratedHeight); });
					break;
				case GameCommand::kOption3:
					open_mode<InfiniteLevelGenerator>(commands, kInfiniteModeName, kInfiniteSaveFilePath,
						[] { return InfiniteLevelGenerator(kGeneratedWidth, kGeneratedHeight); });
					break;
				case GameCommand::kOption4:
					return;
				default:
					break;
			}
		}
	}
};
