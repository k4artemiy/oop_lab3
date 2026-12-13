#include "Robot.hpp"
#include "../status effects/Shield.hpp"
#include "../status effects/Burning.hpp"
#include <algorithm>
#include <stdexcept>

#include "../common/constants.hpp"

Robot::Robot(const int id, const int max_hp, const int dmg, const int max_mp, const bool is_enemy)
	: id_(id),
	hp_(max_hp),
	max_hp_(max_hp),
	dmg_(dmg),
	mp_(max_mp),
	max_mp_(max_mp),
	xp_(0),
	xp_for_level_up_(kXpForLevelUp),
	level_(kLevelStart),
	speed_(kBasicSpeed),
	speed_points_(kBasicSpeed),
	visibility_radius_(kVisionRadius),
	is_enemy_(is_enemy),
	is_alive_(true),
	is_player_(false)
{
	if (id_ <= 0) {
		throw std::invalid_argument("Error: Robot id must be positive.");
	}

	if (max_hp_ <= 0) {
		max_hp_ = kBasicHp;
	}
	hp_ = max_hp_;

	if (dmg_ <= 0) {
		dmg_ = kBasicDmg;
	}

	if (max_mp_ <= 0) {
		max_mp_ = kBasicMp;
	}
	mp_ = max_mp_;
}

Robot::Robot(const RobotState& state)
	: id_(state.id),
	hp_(state.hp),
	max_hp_(state.max_hp),
	dmg_(state.damage),
	mp_(state.mp),
	max_mp_(state.max_mp),
	xp_(state.xp),
	xp_for_level_up_(state.xp_for_level_up),
	level_(state.level),
	speed_(state.speed),
	speed_points_(state.speed_points),
	visibility_radius_(state.vision_radius),
	is_enemy_(state.is_enemy),
	is_alive_(true),
	is_player_(state.is_player),
	pending_abil_(state.has_pending_ability)
{
	const bool is_state_valid = id_ > 0 && max_hp_ > 0 && hp_ > 0 && hp_ <= max_hp_ && dmg_ > 0 &&
		max_mp_ > 0 && mp_ >= 0 && mp_ <= max_mp_ && xp_ >= 0 && xp_for_level_up_ > 0 &&
		level_ >= kLevelStart && level_ <= kLevelMax && speed_ > 0 && speed_points_ >= 0 &&
		speed_points_ <= speed_ && visibility_radius_ >= 0 && !(is_enemy_ && is_player_);
	if (!is_state_valid) {
		throw std::invalid_argument("Error: The saved robot has impossible numbers.");
	}
}

RobotState Robot::get_state() const {
	RobotState state;
	state.id = id_;
	state.hp = hp_;
	state.max_hp = max_hp_;
	state.damage = dmg_;
	state.mp = mp_;
	state.max_mp = max_mp_;
	state.xp = xp_;
	state.xp_for_level_up = xp_for_level_up_;
	state.level = level_;
	state.speed = speed_;
	state.speed_points = speed_points_;
	state.vision_radius = visibility_radius_;
	state.is_enemy = is_enemy_;
	state.is_player = is_player_;
	state.has_pending_ability = pending_abil_;
	return state;
}

void Robot::level_up() {
	level_ += 1;
	xp_for_level_up_ += kXpGrowthFactor;

	max_hp_ +=  kHpGrowthFactor;
	hp_ += kHpGrowthFactor;
	dmg_ += kDmgGrowthFactor;
	speed_ += kSpeedGrowthFactor;
	speed_points_ += kSpeedGrowthFactor;

	if (is_player_) {
		pending_abil_ = true;
	}
}

int Robot::get_id() const {
	return id_;
}

int Robot::get_level() const {
	return level_;
}

int Robot::get_hp() const {
	return hp_;
}

int Robot::get_max_hp() const {
	return max_hp_;
}

int Robot::get_mp() const {
	return mp_;
}

int Robot::get_max_mp() const {
	return max_mp_;
}

int Robot::get_dmg() const {
	return dmg_;
}

int Robot::get_speed_points() const {
	return speed_points_;
}

int Robot::get_vision_radius() const {
	return visibility_radius_;
}

bool Robot::is_enemy() const {
	return is_enemy_;
}

bool Robot::is_alive() const {
	return is_alive_;
}

bool Robot::is_player() const {
	return is_player_;
}

void Robot::set_player() {
	is_player_ = true;
}

void Robot::take_damage(int amount) {
	for (auto& status : statuses_) {
		if (status->get_type() == StatusType::kShield && amount > 0) {
			static_cast<Shield*>(status.get())->absorb(amount);
		}
	}
	if (hp_ <= amount) {
		hp_ = 0;
		is_alive_ = false;
	}
	else {
		hp_ -= amount;
	}
}

void Robot::reduce_speed_points(int amount) {
	speed_points_ = std::max(0, speed_points_ - amount);
}

void Robot::restore_speed_points() {
	speed_points_ = speed_;
}

void Robot::reduce_mp(int amount) {
	mp_ = std::max(0, mp_ - amount);
}

void Robot::restore_mp() {
	mp_ = std::min(mp_ + kMpRestorePerTurn, max_mp_);
}

void Robot::heal(int amount) {
	if (amount <= 0) {
		return;
	}
	hp_ = std::min(hp_ + amount, max_hp_);
}

int Robot::get_xp() const {
	return xp_;
}

void Robot::advance_to_level(const int target_level) {
	const int capped_level = std::min(target_level, kLevelMax);
	while (level_ < capped_level) {
		level_up();
	}
}

void Robot::reset_for_next_level() {
	mp_ = max_mp_;
	speed_points_ = speed_;
	statuses_.clear();
}

void Robot::add_xp(int amount) {
	if (level_ != kLevelMax) {
		xp_ += amount;
	}
	while (level_ != kLevelMax && xp_ >= xp_for_level_up_) {
		xp_ -= xp_for_level_up_;
		level_up();
	}
}

void Robot::add_restored_status(std::unique_ptr<StatusEffect> status) {
	if (!status) {
		return;
	}
	if (has_status(status->get_type())) {
		throw std::invalid_argument("Error: The saved robot has the same status twice.");
	}
	statuses_.push_back(std::move(status));
}

void Robot::add_ability(std::unique_ptr<Ability> ability) {
	if (ability) {
		abilities_.push_back(std::move(ability));
	}
}

bool Robot::has_ability(const std::string &name) const {
	for (const auto& ability : abilities_) {
		if (ability->get_name() == name) {
			return true;
		}
	}
	return false;
}

size_t Robot::get_ability_count() const {
	return abilities_.size();
}

const Ability *Robot::get_ability(size_t index) const {
	if (index >= abilities_.size()) {
		return nullptr;
	}
	return abilities_[index].get();
}

void Robot::upgrade_ability(size_t i) {
	if (i < abilities_.size()) {
		abilities_[i]->upgrade();
	}
}

bool Robot::has_pending_abil() const {
	return pending_abil_;
}

void Robot::set_pending_abil() {
	pending_abil_ = true;
}

void Robot::clear_pending_abil() {
	pending_abil_ = false;
}

void Robot::add_status(std::unique_ptr<StatusEffect> status) {
	if (!status) {
		return;
	}
	for (auto& existing : statuses_) {
		if (existing->get_type() == status->get_type()) {
			existing->apply(*this);
			return;
		}
	}
	status->apply(*this);
	statuses_.push_back(std::move(status));
}

bool Robot::has_status(StatusType id) const {
	for (const auto& status : statuses_) {
		if (status->get_type() == id) {
			return true;
		}
	}
	return false;
}

void Robot::remove_status(StatusType id) {
	for (auto st = statuses_.begin(); st != statuses_.end(); st++) {
		if ((*st)->get_type() == id) {
			statuses_.erase(st);
			return;
		}
	}
}

void Robot::tick_statuses() {
	for (auto& status : statuses_) {
		status->tick(*this);
	}
	auto st = statuses_.begin();
	while (st != statuses_.end()) {
		if ((*st)->is_expired()) {
			st = statuses_.erase(st);
		} else {
			st++;
		}
	}
}

const std::vector<std::unique_ptr<StatusEffect>>& Robot::get_statuses() const {
	return statuses_;
}

int Robot::get_shield() const {
	int total = 0;
	for (const auto& status : statuses_) {
		if (status->get_type() == StatusType::kShield) {
			total += static_cast<Shield*>(status.get())->get_block();
		}
	}
	return total;
}

int Robot::get_slow_count() const {
	int total = 0;
	for (const auto& status : statuses_) {
		if (status->get_type() == StatusType::kSlowdown) {
			total += 1;
		}
	}
	return total;
}

int Robot::get_burning_count() const {
	int total = 0;
	for (const auto& status : statuses_) {
		if (status->get_type() == StatusType::kBurning) {
			total += static_cast<Burning*>(status.get())->get_turns_left_count();
		}
	}
	return total;
}

ActionResult Robot::interact(Robot& target) {
	ActionResult action_result;

	if (!is_alive()) {
		return action_result;
	}

	if (is_player()) {
		action_result.source_is_player = true;
	}

	action_result.source_is_enemy = is_enemy_;
	action_result.target_is_enemy = target.is_enemy();
	action_result.source_id = id_;
	action_result.target_id = target.get_id();

	if (target.is_player()) {
		action_result.target_is_player = true;
	}

	if ((is_enemy_ && target.is_enemy()) || (!is_enemy_ && !target.is_enemy())) {
		const int hp_amount = dmg_ / kDmgToHealFactor;
		target.heal(hp_amount);

		action_result.is_attack = false;
		action_result.amount = hp_amount;
		action_result.target_killed = false;
	}
	else {
		target.take_damage(dmg_);

		action_result.source_level_prev = level_;

		if (!target.is_alive()) {
			add_xp(kXpForKilling);
		}

		action_result.source_level_new = level_;
		action_result.is_attack = true;
		action_result.amount = dmg_;
		action_result.target_killed = !target.is_alive();
	}

	action_result.occurred = true;

	return action_result;
}
