#pragma once

#include "Features/Characteristics/Position.hpp"
#include "Core/Unit.hpp"
#include "Features/Abilities/MeleeAttack.hpp"
#include "Features/Abilities/Movable.hpp"
#include "Features/Abilities/RangedAttack.hpp"
#include "Features/Characteristics/Agility.hpp"
#include "Features/Characteristics/Health.hpp"
#include "Features/Characteristics/Range.hpp"
#include "Features/Characteristics/Size.hpp"
#include "Features/Characteristics/Strength.hpp"

#include <variant>

namespace sw::features
{
	using Arena = core::Unit<
		core::Abilities<>,
		core::Features<Size>>;

	using Swordsman = core::Unit<
		core::Abilities<MeleeAttack, Movable>,
		core::Features<Position, Health, Strength>>;

	using Hunter = core::Unit<
		core::Abilities<RangedAttack, MeleeAttack, Movable>,
		core::Features<Position, Health, Agility, Strength, Range>>;

	using AnyUnit = std::variant<Swordsman, Hunter>;
}
