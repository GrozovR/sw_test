#pragma once

#include "Core/AbilityExecutor.hpp"
#include "Core/Random.hpp"
#include "IO/System/EventLog.hpp"

#include <cstdint>
#include <variant>

namespace sw::core
{
	template <typename TRegistry, typename TRules, typename TContext>
	class Simulation
	{
	public:
		Simulation(TRegistry& registry, EventLog& eventLog, Random& random) :
				_registry(registry),
				_eventLog(eventLog),
				_random(random)
		{}

		void run(uint64_t firstTick)
		{
			bool acted = true;

			for (uint64_t tick = firstTick; TRules::battleGoesOn(_registry, acted); ++tick)
			{
				acted = playTick(tick);
				TRules::afterTick(_registry, _eventLog, tick);
			}
		}

	private:
		bool playTick(uint64_t tick)
		{
			bool acted = false;

			for (auto& slot : _registry.slots())
			{
				TContext context(_registry, _eventLog, _random, tick, slot.id);

				const bool turnSpent = std::visit(
						[&context](auto& unit)
						{
							AbilityExecutor executor(context, unit);
							return unit.visit_abilities(executor);
						},
						slot.unit);

				acted = turnSpent || acted;
			}

			return acted;
		}

		TRegistry& _registry;
		EventLog& _eventLog;
		Random& _random;
	};
}
