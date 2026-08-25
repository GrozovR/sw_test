#pragma once

#include "Features/Characteristics/Health.hpp"
#include "IO/Events/UnitDied.hpp"
#include "IO/System/EventLog.hpp"

#include <algorithm>
#include <cstdint>
#include <type_traits>
#include <variant>

namespace sw::features
{
	struct WorldRules
	{
		template <typename TUnit>
		static bool remains(const TUnit& unit)
		{
			return std::visit(
					[](const auto& archetype)
					{
						using Archetype = std::decay_t<decltype(archetype)>;

						if constexpr (Archetype::template hasFeature<Health>)
						{
							return archetype.template getFeature<Health>().isAlive();
						}
						else
						{
							return true;
						}
					},
					unit);
		}

		template <typename TUnit>
		static void farewell(EventLog& eventLog, uint64_t tick, uint32_t id, const TUnit& unit)
		{
			std::visit(
					[&eventLog, tick, id](const auto& archetype)
					{
						using Archetype = std::decay_t<decltype(archetype)>;

						if constexpr (Archetype::template hasFeature<Health>)
						{
							eventLog.log(tick, io::UnitDied{id});
						}
					},
					unit);
		}

		template <typename TRegistry>
		static void afterTick(TRegistry& registry, EventLog& eventLog, uint64_t tick)
		{
			auto& slots = registry.slots();

			const auto gone = std::remove_if(
					slots.begin(),
					slots.end(),
					[&eventLog, tick](auto& slot)
					{
						if (remains(slot.unit))
						{
							return false;
						}

						farewell(eventLog, tick, slot.id, slot.unit);

						return true;
					});

			slots.erase(gone, slots.end());
		}

		template <typename TRegistry>
		static bool battleGoesOn(const TRegistry& registry, bool acted)
		{
			return registry.slots().size() > 1 && acted;
		}
	};
}
