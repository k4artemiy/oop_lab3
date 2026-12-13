#include "SnapshotCapturer.hpp"

GeneratorInfo SnapshotCapturer::describe_generator(const LevelGenerator& generator) const {
	return {generator.get_kind(), generator.get_level_count()};
}

std::vector<StatusSnapshot> SnapshotCapturer::capture_statuses(
		const std::vector<std::unique_ptr<StatusEffect>>& statuses) const {
	std::vector<StatusSnapshot> snapshots;
	for (const std::unique_ptr<StatusEffect>& status : statuses) {
		if (!status->is_expired()) {
			snapshots.push_back({status->get_type(), status->get_state()});
		}
	}
	return snapshots;
}

std::vector<AbilitySnapshot> SnapshotCapturer::capture_abilities(const Robot& robot) const {
	std::vector<AbilitySnapshot> snapshots;
	for (size_t i = 0; i < robot.get_ability_count(); i++) {
		const Ability* ability = robot.get_ability(i);
		snapshots.push_back({ability->get_type(), ability->get_upgrade_count()});
	}
	return snapshots;
}

RobotSnapshot SnapshotCapturer::capture_robot(const Robot& robot, const Field& field) const {
	RobotSnapshot snapshot;
	snapshot.state = robot.get_state();
	snapshot.position = field.get_robot_position(robot.get_id());
	snapshot.abilities = capture_abilities(robot);
	snapshot.statuses = capture_statuses(robot.get_statuses());
	return snapshot;
}

std::vector<CellSnapshot> SnapshotCapturer::capture_cells(const Field& field) const {
	std::vector<CellSnapshot> snapshots;
	for (int x = 0; x < field.get_width(); x++) {
		for (int y = 0; y < field.get_height(); y++) {
			const Cell& cell = field.get_cell({x, y});
			const bool is_ordinary_cell = cell.is_passable() && cell.get_move_cost() == 1 &&
				!cell.is_discovered() && !cell.has_statuses();
			if (is_ordinary_cell) {
				continue;
			}
			snapshots.push_back({{x, y}, cell.is_passable(), cell.get_move_cost(), cell.is_discovered(),
				capture_statuses(cell.get_cell_statuses())});
		}
	}
	return snapshots;
}

LevelSnapshot SnapshotCapturer::capture_level(const Level& level) const {
	LevelSnapshot snapshot;
	snapshot.name = level.name;
	snapshot.seed = level.seed;
	snapshot.width = level.field.get_width();
	snapshot.height = level.field.get_height();
	snapshot.arena_position = level.field.get_arena_position();
	snapshot.cells = capture_cells(level.field);

	for (const std::vector<Robot*>* team : {&level.allies, &level.enemies}) {
		for (const Robot* robot : *team) {
			if (robot->is_alive()) {
				snapshot.robots.push_back(capture_robot(*robot, level.field));
			}
		}
	}
	return snapshot;
}

GameSnapshot SnapshotCapturer::capture(const LevelGenerator& generator, const size_t level_index,
		const Level& level, const LevelTurnState& turn_state) const {
	GameSnapshot snapshot;
	snapshot.generator = describe_generator(generator);
	snapshot.level_index = level_index;
	snapshot.turn_state = turn_state;
	snapshot.level = capture_level(level);
	return snapshot;
}
