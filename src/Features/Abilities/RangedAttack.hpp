#pragma once

#include "Features/Characteristics/Agility.hpp"
#include "Features/Characteristics/Health.hpp"
#include "Features/Characteristics/Range.hpp"
#include "Features/Effects/Damage.hpp"

namespace sw::features
{
	class RangedAttack
	{
	public:
		template <typename Context, typename Self>
		bool tryExecute(Context& ctx, Self& self)
		{
			if (not ctx.findUnits(1, 1).empty())
			{
				return false;
			}

			auto targets = ctx.template findUnits<Health>(2,
				self.template getFeature<Range>().value(), Alive{});
			if (targets.empty())
			{
				return false;
			}

			ctx.applyToTarget(ctx.random().pick(targets),
				Damage{self.template getFeature<Agility>().value()});

			return true;
		}
	};
}
