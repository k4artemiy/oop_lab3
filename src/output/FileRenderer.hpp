#pragma once

#include <fstream>
#include <map>
#include <sstream>
#include "../common/TextTools.hpp"
#include "Renderer.hpp"

class FileRenderer : public Renderer {
private:
	using Key = std::pair<DisplayMode, char>;
	using Style = std::pair<char, std::string>;
	std::map<Key, Style> styles_;
	std::string warning_;

	bool parse_rule(const std::string& line) {
		static const std::map<std::string, DisplayMode> modes = {
			{"default", DisplayMode::kDefault}, {"enemies", DisplayMode::kEnemies},
			{"allies", DisplayMode::kAllies}, {"walls", DisplayMode::kWalls},
			{"statuses", DisplayMode::kStatusCells}, {"all", DisplayMode::kAll}
		};
		static const std::map<std::string, char> entities = {
			{"player", 'P'}, {"enemy", 'E'}, {"ally", 'A'}, {"wall", '#'},
			{"floor", '.'}, {"arena", '*'}, {"hidden", '?'}, {"status", 'S'},
			{"cost2", '2'}, {"cost3", '3'}, {"cost4", '4'}, {"cost5", '5'}
		};
		static const std::map<std::string, std::string> colors = {
			{"default", "0"}, {"black", "30"}, {"red", "31"}, {"green", "32"},
			{"yellow", "33"}, {"blue", "34"}, {"magenta", "35"}, {"cyan", "36"}, {"white", "37"}
		};
		std::istringstream input(line);
		std::string mode, entity, symbol, color, extra;
		if (!(input >> mode >> entity >> symbol >> color) || input >> extra ||
				!modes.count(mode)) {
			return false;
		}
		if (symbol != "keep" && (symbol.size() != 1 || symbol.front() < '!' || symbol.front() > '~')) {
			return false;
		}
		if (entities.count(entity)) {
			entity = entities.at(entity);
		}
		if (entity.size() != 1 || std::string("PEA#.*?2345S").find(entity.front()) == std::string::npos) {
			return false;
		}
		if (colors.count(color)) {
			color = colors.at(color);
		}
		if (color != "0" && (color.size() != 2 || color < "30" || color > "37")) {
			return false;
		}
		const std::string ansi = color == "0" ? "" : "\033[" + color + "m";
		const char replacement = symbol == "keep" ? '\0' : symbol.front();
		return styles_.emplace(Key{modes.at(mode), entity.front()}, Style{replacement, ansi}).second;
	}

protected:
	void customize(DisplayMode mode, char entity, char& symbol, std::string& color) const override {
		auto rule = styles_.find({mode, entity});
		if (rule == styles_.end() && entity == 'S') {
			rule = styles_.find({mode, symbol});
		}
		if (rule != styles_.end()) {
			if (rule->second.first != '\0') {
				symbol = rule->second.first;
			}
			color = rule->second.second;
		}
	}

public:
	explicit FileRenderer(const std::string& path = "visuals.cfg") {
		std::ifstream file(path);
		TextTools text;
		std::string line;
		int number = 0;
		while (std::getline(file, line)) {
			if (++number == 1) {
				text.remove_byte_order_mark(line);
			}
			line = text.trim(line);
			if (!line.empty() && line.front() != '#' && !parse_rule(line)) {
				warning_ = path + " line " + std::to_string(number) + ": invalid or duplicate rule. Default view.";
				styles_.clear();
				return;
			}
		}
		if (!file.eof() || styles_.empty()) {
			warning_ = "Cannot read rules from " + path + ". Default view.";
			styles_.clear();
		}
	}

	std::string get_warning() const override { return warning_; }
};
