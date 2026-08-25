#pragma once

#include <cstdint>
#include <variant>

namespace sw::features
{
	struct Position
	{
		uint32_t x{};
		uint32_t y{};

		bool operator==(const Position& other) const = default;
	};

	inline uint32_t distance(const Position& from, const Position& to)
	{
		const uint32_t dx = (from.x > to.x) ? from.x - to.x : to.x - from.x;
		const uint32_t dy = (from.y > to.y) ? from.y - to.y : to.y - from.y;

		return (dx > dy) ? dx : dy;
	}

	template <typename TUnit>
	Position& positionOf(TUnit& unit)
	{
		return std::visit([](auto& archetype) -> Position& { return archetype.template getFeature<Position>(); }, unit);
	}

	template <typename TUnit>
	const Position& positionOf(const TUnit& unit)
	{
		return std::visit(
				[](const auto& archetype) -> const Position& { return archetype.template getFeature<Position>(); },
				unit);
	}
}
