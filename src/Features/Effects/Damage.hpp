#pragma once

#include "Features/Characteristics/Health.hpp"
#include "IO/Events/UnitAttacked.hpp"

#include <cstdint>

namespace sw::features
{
	class Damage
	{
	public:
		explicit Damage(uint32_t amount) :
				_amount(amount)
		{}

		template <typename TArchetype>
		uint32_t apply(TArchetype& target) const
		{
			if constexpr (TArchetype::template hasFeature<Health>)
			{
				auto& health = target.template getFeature<Health>();
				health.takeDamage(_amount);

				return health.value();
			}
			else
			{
				return 0;
			}
		}

		io::UnitAttacked describe(uint32_t actorId, uint32_t targetId, uint32_t hpLeft) const
		{
			return io::UnitAttacked{actorId, targetId, _amount, hpLeft};
		}

	private:
		uint32_t _amount;
	};
}
