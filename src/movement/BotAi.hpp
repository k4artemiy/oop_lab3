#pragma once
#include <vector>
#include "../field/Field.hpp"

#include "BotAbilityAction.hpp"

class BotAi {
private:
	CellPosition find_target(Field& field, Robot& bot) const;
	std::vector<char> build_path(Field& field, Robot& bot, CellPosition target_pos) const;
	int get_distance(CellPosition a, CellPosition b) const;

public:
	BotAi() = default;
	std::vector<char> generate_path(Field& field, Robot& bot) const;
	BotAbilityAction execute_abil(Field& field, Robot& bot) const;
};
