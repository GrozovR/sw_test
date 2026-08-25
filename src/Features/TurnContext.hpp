#pragma once

#include "Core/Random.hpp"
#include "Core/Unit.hpp"
#include "Features/Characteristics/Position.hpp"
#include "IO/Events/MarchEnded.hpp"
#include "IO/Events/UnitMoved.hpp"
#include "IO/System/EventLog.hpp"

#include <cstdint>
#include <type_traits>
#include <variant>
#include <vector>

namespace sw::features
{
	template <typename TRegistry>
	class TurnContext
	{
	public:
		TurnContext(TRegistry& registry, EventLog& eventLog, core::Random& random, uint64_t tick, uint32_t actorId) :
				_registry(registry),
				_eventLog(eventLog),
				_random(random),
				_tick(tick),
				_actorId(actorId)
		{}

		Position position() const
		{
			return positionOf(_registry.find(_actorId)->unit);
		}

		void moveTo(const Position& position)
		{
			positionOf(_registry.find(_actorId)->unit) = position;

			_eventLog.log(_tick, io::UnitMoved{_actorId, position.x, position.y});
		}

		void finishMarch()
		{
			const Position at = position();

			_eventLog.log(_tick, io::MarchEnded{_actorId, at.x, at.y});
		}

		template <typename... TRequired, typename TCriterion>
		std::vector<uint32_t> findUnits(TCriterion criterion) const
		{
			std::vector<uint32_t> units;
			const Position from = position();

			for (const auto& slot : _registry.slots())
			{
				if (slot.id == _actorId)
				{
					continue;
				}

				const uint32_t range = distance(from, positionOf(slot.unit));

				const bool suitable = std::visit(
						[&criterion, range](const auto& unit)
						{
							using Archetype = std::decay_t<decltype(unit)>;

							if constexpr (core::hasAllFeatures<Archetype, TRequired...>())
							{
								return criterion(unit, range);
							}
							else
							{
								return false;
							}
						},
						slot.unit);

				if (suitable)
				{
					units.push_back(slot.id);
				}
			}

			return units;
		}

		template <typename... TRequired>
		std::vector<uint32_t> findUnits(uint32_t minDistance, uint32_t maxDistance) const
		{
			return findUnits<TRequired...>(
					[minDistance, maxDistance](const auto&, uint32_t range)
					{ return range >= minDistance && range <= maxDistance; });
		}

		template <typename... TRequired, typename TPredicate>
		std::vector<uint32_t> findUnits(uint32_t minDistance, uint32_t maxDistance, TPredicate predicate) const
		{
			return findUnits<TRequired...>(
					[minDistance, maxDistance, predicate](const auto& unit, uint32_t range)
					{ return range >= minDistance && range <= maxDistance && predicate(unit); });
		}

		template <typename TPredicate>
		bool isOccupied(const Position& cell, TPredicate predicate) const
		{
			for (const auto& slot : _registry.slots())
			{
				if (slot.id == _actorId || not (positionOf(slot.unit) == cell))
				{
					continue;
				}

				if (std::visit([&predicate](const auto& unit) { return predicate(unit); }, slot.unit))
				{
					return true;
				}
			}

			return false;
		}

		template <typename TEffect>
		void applyToTarget(uint32_t targetId, const TEffect& effect)
		{
			auto* target = _registry.find(targetId);
			if (target == nullptr)
			{
				return;
			}

			const auto result = std::visit(
					[&effect](auto& archetype) { return effect.apply(archetype); },
					target->unit);

			_eventLog.log(_tick, effect.describe(_actorId, targetId, result));
		}

		core::Random& random()
		{
			return _random;
		}

		const auto& arena() const
		{
			return _registry.arena();
		}

	private:
		TRegistry& _registry;
		EventLog& _eventLog;
		core::Random& _random;
		uint64_t _tick;
		uint32_t _actorId;
	};
}
