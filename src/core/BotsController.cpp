#include "BotsController.hpp"

#include "../common/constants.hpp"

BotsController::BotsController(Field& field, ActionSystem& action_system)
	: field_(field),
	action_system_(action_system)
{}

bool BotsController::can_act(const Robot& bot) const {
	return bot.is_alive() && !bot.has_status(StatusType::kSlowdown);
}

void BotsController::execute_turn(Robot& bot) {
	action_system_.clear_log();

	use_chosen_ability(bot);
	if (!bot.is_alive()) {
		return;
	}
	move_along_path(bot);
}

void BotsController::use_chosen_ability(Robot& bot) {
	const BotAbilityAction action = bot_ai_.execute_abil(field_, bot);
	if (action.choice <= 0) {
		return;
	}

	const Ability* ability = bot.get_ability(static_cast<size_t>(action.choice - 1));
	if (ability == nullptr) {
		return;
	}
	action_system_.use_ability(field_, bot, *ability, action.target_x, action.target_y);
}

void BotsController::move_along_path(Robot& bot) {
	for (const char direction : bot_ai_.generate_path(field_, bot)) {
		if (direction == kSkip) {
			break;
		}
		action_system_.move_robot(field_, bot, direction);
	}
}
