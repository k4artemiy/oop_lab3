#pragma once

#include "../entities/Robot.hpp"
#include "../field/Field.hpp"
#include "../movement/ActionSystem.hpp"
#include "../movement/BotAi.hpp"

class BotsController {
private:
	Field& field_;
	ActionSystem& action_system_;
	BotAi bot_ai_;

	void use_chosen_ability(Robot& bot);
	void move_along_path(Robot& bot);

public:
	BotsController(Field& field, ActionSystem& action_system);

	bool can_act(const Robot& bot) const;
	void execute_turn(Robot& bot);
};
