#include "SnapshotRestorer.hpp"

#include <set>
#include <stdexcept>
#include <utility>

#include "../common/constants.hpp"

void SnapshotRestorer::fail(const std::string& message) const {
	throw std::runtime_error("The save is not correct: " + message);
}

void SnapshotRestorer::check_position_is_inside(const Field& field, const CellPosition position,
		const std::string& what) const {
	if (!field.is_valid_position(position)) {
		fail(what + " is outside of the field.");
	}
}

std::unique_ptr<StatusEffect> SnapshotRestorer::restore_status(const StatusSnapshot& snapshot) const {
	std::unique_ptr<StatusEffect> status = status_factory_.create(snapshot.type);
	status->set_state(snapshot.values);
	return status;
}

void SnapshotRestorer::restore_terrain(Field& field, const LevelSnapshot& snapshot) const {
	check_position_is_inside(field, snapshot.arena_position, "The arena");
	field.set_arena(snapshot.arena_position);

	std::set<std::pair<int, int>> seen_positions;
	for (const CellSnapshot& cell_snapshot : snapshot.cells) {
		const CellPosition position = cell_snapshot.position;
		check_position_is_inside(field, position, "A saved cell");
		if (!seen_positions.insert({position.x, position.y}).second) {
			fail("The cell (" + std::to_string(position.x) + ", " + std::to_string(position.y) +
				") is saved twice.");
		}
		if (cell_snapshot.move_cost < 1 || cell_snapshot.move_cost > kMaxMoveCost) {
			fail("A cell has the move cost " + std::to_string(cell_snapshot.move_cost) + ".");
		}
		if (cell_snapshot.statuses.size() > static_cast<size_t>(kMaxStatusPerCell)) {
			fail("A cell has too many statuses.");
		}

		if (!cell_snapshot.is_passable) {
			field.set_wall(position);
		}
		field.set_cell_move_cost(position, cell_snapshot.move_cost);
		if (cell_snapshot.is_discovered) {
			field.discover_cell(position);
		}
		for (const StatusSnapshot& status_snapshot : cell_snapshot.statuses) {
			field.get_cell(position).add_status(restore_status(status_snapshot));
		}
	}

	if (!field.get_cell(snapshot.arena_position).is_passable()) {
		fail("The arena is inside a wall.");
	}
}

void SnapshotRestorer::restore_robot(const RobotSnapshot& snapshot, RobotStorage& storage, Level& level) const {
	Robot& robot = storage.restore_robot(snapshot.state);

	std::set<AbilityId> known_abilities;
	for (const AbilitySnapshot& ability_snapshot : snapshot.abilities) {
		if (!known_abilities.insert(ability_snapshot.ability_id).second) {
			fail("A robot has the same ability twice.");
		}
		if (ability_snapshot.upgrade_count < 0 || ability_snapshot.upgrade_count > kMaxAbilityUpgrades) {
			fail("An ability has a wrong number of upgrades.");
		}
		std::unique_ptr<Ability> ability = ability_factory_.create(ability_snapshot.ability_id);
		for (int i = 0; i < ability_snapshot.upgrade_count; i++) {
			ability->upgrade();
		}
		robot.add_ability(std::move(ability));
	}

	for (const StatusSnapshot& status_snapshot : snapshot.statuses) {
		robot.add_restored_status(restore_status(status_snapshot));
	}

	check_position_is_inside(level.field, snapshot.position, "A robot");
	level.field.set_robot(robot, snapshot.position);

	if (robot.is_enemy()) {
		level.enemies.push_back(&robot);
		return;
	}
	level.allies.push_back(&robot);
	if (robot.is_player()) {
		if (level.player != nullptr) {
			fail("There is more than one player.");
		}
		level.player = &robot;
	}
}

Level SnapshotRestorer::restore_level(const LevelSnapshot& snapshot, RobotStorage& storage) const {
	if (snapshot.width < kMinWidth || snapshot.width > kMaxWidth ||
			snapshot.height < kMinHeight || snapshot.height > kMaxHeight) {
		fail("The field size " + std::to_string(snapshot.width) + "x" + std::to_string(snapshot.height) +
			" is not allowed.");
	}

	Field field(snapshot.width, snapshot.height);
	restore_terrain(field, snapshot);

	Level level{snapshot.name, std::move(field), {}, {}, nullptr, snapshot.seed};
	for (const RobotSnapshot& robot_snapshot : snapshot.robots) {
		restore_robot(robot_snapshot, storage, level);
	}

	if (level.player == nullptr) {
		fail("There is no player.");
	}
	if (level.enemies.empty()) {
		fail("There are no enemies, so the level is already won.");
	}
	return level;
}

RestoredGame SnapshotRestorer::restore(const GameSnapshot& snapshot) const {
	if (snapshot.turn_state.current_turn < 1) {
		fail("The turn number must be positive.");
	}

	try {
		RestoredGame restored;
		restored.level_index = snapshot.level_index;
		restored.turn_state = snapshot.turn_state;
		restored.level = std::make_unique<Level>(restore_level(snapshot.level, restored.storage));
		return restored;
	} catch (const std::logic_error& error) {
		fail(error.what());
	}
}
