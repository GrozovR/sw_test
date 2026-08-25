#pragma once

#include "Core/Simulation.hpp"
#include "Core/UnitRegistry.hpp"
#include "Features/TurnContext.hpp"
#include "Features/Units.hpp"
#include "Features/WorldRules.hpp"
#include "IO/Commands/CreateMap.hpp"
#include "IO/Commands/March.hpp"
#include "IO/Commands/SpawnHunter.hpp"
#include "IO/Commands/SpawnSwordsman.hpp"
#include "IO/Events/MapCreated.hpp"
#include "IO/Events/MarchStarted.hpp"
#include "IO/Events/UnitSpawned.hpp"
#include "IO/System/EventLog.hpp"

#include <cstdint>
#include <random>
#include <type_traits>
#include <variant>

namespace sw
{
	class Engine
	{
	public:
		void onCreateMap(const io::CreateMap& command)
		{
			_registry.arena() = features::Arena{features::Size{command.width, command.height}};
			_eventLog.log(ScenarioTick, io::MapCreated{command.width, command.height});
		}

		void onSpawnSwordsman(const io::SpawnSwordsman& command)
		{
			_registry.add(
					command.unitId,
					features::Swordsman{
							features::MeleeAttack{},
							features::Movable{},
							features::Position{command.x, command.y},
							features::Health{command.hp},
							features::Strength{command.strength}});

			_eventLog.log(ScenarioTick, io::UnitSpawned{command.unitId, "Swordsman", command.x, command.y});
		}

		void onSpawnHunter(const io::SpawnHunter& command)
		{
			_registry.add(
					command.unitId,
					features::Hunter{
							features::RangedAttack{},
							features::MeleeAttack{},
							features::Movable{},
							features::Position{command.x, command.y},
							features::Health{command.hp},
							features::Agility{command.agility},
							features::Strength{command.strength},
							features::Range{command.range}});

			_eventLog.log(ScenarioTick, io::UnitSpawned{command.unitId, "Hunter", command.x, command.y});
		}

		void onMarch(const io::March& command)
		{
			auto* slot = _registry.find(command.unitId);
			if (slot == nullptr)
			{
				return;
			}

			const features::Position target{command.targetX, command.targetY};

			const bool ordered = std::visit(
					[&target](auto& unit)
					{
						using Unit = std::decay_t<decltype(unit)>;

						if constexpr (Unit::template hasAbility<features::Movable>)
						{
							unit.template getAbility<features::Movable>().setTarget(target);

							return true;
						}
						else
						{
							return false;
						}
					},
					slot->unit);

			if (!ordered)
			{
				return;
			}

			const features::Position from = features::positionOf(slot->unit);

			_eventLog.log(
					ScenarioTick,
					io::MarchStarted{command.unitId, from.x, from.y, target.x, target.y});
		}

		void run()
		{
			Loop simulation(_registry, _eventLog, _random);
			simulation.run(ScenarioTick + 1);
		}

	private:
		using Registry = core::UnitRegistry<features::AnyUnit, features::Arena>;
		using Loop = core::Simulation<Registry, features::WorldRules, features::TurnContext<Registry>>;

		static constexpr uint64_t ScenarioTick = 1;

		Registry _registry;
		EventLog _eventLog;
		core::Random _random{std::random_device{}()};
	};
}
