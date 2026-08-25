#pragma once

#include "Features/Characteristics/Position.hpp"
#include "Features/Characteristics/Size.hpp"

#include <cstdint>
#include <optional>

namespace sw::features
{
	struct Incorporeal
	{};

	struct BlocksMovement
	{
		template <typename Unit>
		bool operator()(const Unit&) const
		{
			return not Unit::template hasFeature<Incorporeal>;
		}
	};

	class Movable
	{
	public:
		void setTarget(const Position& target)
		{
			_target = target;
		}

		template <typename Context, typename Self>
		bool tryExecute(Context& ctx, Self&)
		{
			if (!_target)
			{
				return false;
			}

			const Position from = ctx.position();
			const Position step = stepTowards(from, *_target);

			if (step == from)
			{
				finishMarch(ctx);

				return false;
			}

			if (not ctx.arena().template getFeature<Size>().contains(step))
			{
				return false;
			}

			if (ctx.isOccupied(step, BlocksMovement{}))
			{
				return false;
			}

			ctx.moveTo(step);

			if (step == *_target)
			{
				finishMarch(ctx);
			}

			return true;
		}

	private:
		static uint32_t advance(uint32_t from, uint32_t to)
		{
			if (from < to)
			{
				return from + 1;
			}

			return (from > to) ? from - 1 : from;
		}

		static Position stepTowards(const Position& from, const Position& to)
		{
			return Position{advance(from.x, to.x), advance(from.y, to.y)};
		}

		template <typename Context>
		void finishMarch(Context& ctx)
		{
			_target.reset();
			ctx.finishMarch();
		}

		std::optional<Position> _target;
	};
}
