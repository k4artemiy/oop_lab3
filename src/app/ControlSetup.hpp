#pragma once

#include "../output/Renderer.hpp"
#include "../input/CommandReader.hpp"
#include "../input/KeyBindingsLoader.hpp"

class ControlSetup {
public:
	CommandReader create(KeyReader& keys, Renderer& renderer, const std::string& path) const {
		const ControlsLoadResult controls = KeyBindingsLoader().load(path);

		if (controls.has_problems()) {
			std::vector<std::string> notice = {"The controls file is not correct, default controls are used:"};
			for (const std::string& problem : controls.get_problems()) {
				notice.push_back("  - " + problem);
			}
			notice.push_back("Press any key to continue...");
			renderer.render_notice(notice);
			keys.read_key();
		}
		return CommandReader(keys, controls.get_key_bindings());
	}
};
