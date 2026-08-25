#pragma once


#include <cstdint>
#include <utility>
#include <vector>

namespace sw::core
{
	template <typename TUnit>
	struct UnitSlot
	{
		uint32_t id{};
		TUnit unit;
	};

	template <typename TUnit, typename TArena>
	class UnitRegistry
	{
	public:
		using Slot = UnitSlot<TUnit>;

		void add(uint32_t id, TUnit unit)
		{
			_slots.push_back(Slot{id, std::move(unit)});
		}

		Slot* find(uint32_t id)
		{
			for (auto& slot : _slots)
			{
				if (slot.id == id)
				{
					return &slot;
				}
			}

			return nullptr;
		}

		std::vector<Slot>& slots()
		{
			return _slots;
		}

		const std::vector<Slot>& slots() const
		{
			return _slots;
		}

		TArena& arena()
		{
			return _arena;
		}

		const TArena& arena() const
		{
			return _arena;
		}

	private:
		std::vector<Slot> _slots;
		TArena _arena;
	};
}
