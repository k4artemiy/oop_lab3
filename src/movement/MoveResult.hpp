#pragma once

enum class MoveError {
	kNone,
	kNotEnoughSpeed,
	kHitWall,
	kInvalidInput,
	kSlowdownBlock
};

struct MoveResult {
	MoveError error = MoveError::kNone;

	bool is_valid() const {
		return error == MoveError::kNone;
	}
};
