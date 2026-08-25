#pragma once

#include "Features/Characteristics/Health.hpp"
#include "Features/Characteristics/Strength.hpp"
#include "Features/Effects/Damage.hpp"

namespace sw::features
{
	class MeleeAttack
	{
	public:
		template <typename Context, typename Self>
		bool tryExecute(Context& ctx, Self& self)
		{
			auto targets = ctx.template findUnits<Health>(1, 1, Alive{});
			if (targets.empty())
			{
				return false;
			}
			ctx.applyToTarget(ctx.random().pick(targets), Damage{self.template getFeature<Strength>().value()});
			return true;
		}
	};
}
