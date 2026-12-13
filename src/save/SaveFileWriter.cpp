#include "SaveFileWriter.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "../common/constants.hpp"

std::string SaveFileWriter::format_numbers(const std::vector<int>& values) const {
	std::string text = std::to_string(values.size());
	for (const int value : values) {
		text += " " + std::to_string(value);
	}
	return text;
}

std::string SaveFileWriter::format_status(const StatusSnapshot& status) const {
	return status_factory_.get_name(status.type) + " " + format_numbers(status.values);
}

std::string SaveFileWriter::format_robot(const RobotSnapshot& robot) const {
	const RobotState& state = robot.state;
	std::ostringstream line;
	line << "robot " << state.id << " " << (state.is_enemy ? "enemy" : "ally") << " " << state.is_player
		 << " " << state.hp << " " << state.max_hp << " " << state.damage
		 << " " << state.mp << " " << state.max_mp
		 << " " << state.xp << " " << state.xp_for_level_up << " " << state.level
		 << " " << state.speed << " " << state.speed_points << " " << state.vision_radius
		 << " " << state.has_pending_ability
		 << " " << robot.position.x << " " << robot.position.y;
	return line.str();
}

std::string SaveFileWriter::to_text(const GameSnapshot& snapshot) const {
	std::ostringstream text;
	const LevelSnapshot& level = snapshot.level;

	text << "OOP_SAVE " << kSaveFormatVersion << "\n";
	text << "generator " << snapshot.generator.kind << " ";
	if (snapshot.generator.level_count.has_value()) {
		text << *snapshot.generator.level_count;
	} else {
		text << "endless";
	}
	text << "\n";
	text << "level_index " << snapshot.level_index << "\n";
	text << "turn " << snapshot.turn_state.current_turn << " " << snapshot.turn_state.is_player_movement_blocked << "\n";
	const auto& turn = snapshot.turn_state;
	if (turn.cursor) {
		text << "input target " << turn.ability_index << " " << turn.cursor->x << " " << turn.cursor->y << "\n";
	} else if (turn.ability_menu_open) {
		text << "input menu\n";
	}
	if (!level.name.empty()) {
		text << "level_name " << level.name << "\n";
	}
	text << "level_seed " << level.seed << "\n";
	text << "field " << level.width << " " << level.height << "\n";
	text << "arena " << level.arena_position.x << " " << level.arena_position.y << "\n";

	for (const CellSnapshot& cell : level.cells) {
		text << "cell " << cell.position.x << " " << cell.position.y << " " << (cell.is_passable ? "open" : "wall")
			 << " " << cell.move_cost << " " << cell.is_discovered << "\n";
		for (const StatusSnapshot& status : cell.statuses) {
			text << "cell_status " << cell.position.x << " " << cell.position.y << " " << format_status(status) << "\n";
		}
	}

	for (const RobotSnapshot& robot : level.robots) {
		text << format_robot(robot) << "\n";
		for (const AbilitySnapshot& ability : robot.abilities) {
			text << "ability " << robot.state.id << " " << ability_factory_.get_name(ability.ability_id) << " "
				 << ability.upgrade_count << "\n";
		}
		for (const StatusSnapshot& status : robot.statuses) {
			text << "status " << robot.state.id << " " << format_status(status) << "\n";
		}
	}

	text << "end\n";
	return text.str();
}

void SaveFileWriter::write_to_file(const GameSnapshot& snapshot, const std::string& file_path) const {
	const std::string temporary_path = file_path + ".tmp";
	{
		std::ofstream file(temporary_path, std::ios::binary | std::ios::trunc);
		file << to_text(snapshot);
		file.flush();
		if (!file) {
			file.close();
			std::filesystem::remove(temporary_path);
			throw std::runtime_error("Can't write the save file '" + file_path + "'.");
		}
	}

	std::error_code error;
	std::filesystem::rename(temporary_path, file_path, error);
	if (error) {
		std::filesystem::remove(temporary_path);
		throw std::runtime_error("Can't replace the save file '" + file_path + "': " + error.message());
	}
}
