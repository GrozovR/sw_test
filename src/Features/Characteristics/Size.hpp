#pragma once

#include "Features/Characteristics/Position.hpp"

#include <cstdint>

namespace sw::features
{
	class Size
	{
	public:
		Size() = default;

		Size(uint32_t width, uint32_t height) :
				_width(width),
				_height(height)
		{}

		bool contains(const Position& cell) const
		{
			return cell.x < _width && cell.y < _height;
		}

	private:
		uint32_t _width{};
		uint32_t _height{};
	};
}
