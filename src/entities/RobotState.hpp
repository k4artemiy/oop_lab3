#pragma once

struct RobotState {
	int id = 0;
	int hp = 0;
	int max_hp = 0;
	int damage = 0;
	int mp = 0;
	int max_mp = 0;
	int xp = 0;
	int xp_for_level_up = 0;
	int level = 1;
	int speed = 0;
	int speed_points = 0;
	int vision_radius = 0;
	bool is_enemy = false;
	bool is_player = false;
	bool has_pending_ability = false;
};
