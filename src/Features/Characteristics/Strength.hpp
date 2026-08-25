#pragma once

#include <cstdint>

namespace sw::features
{
	class Strength
	{
	public:
		explicit Strength(uint32_t value) :
				_value(value)
		{}

		uint32_t value() const
		{
			return _value;
		}

	private:
		uint32_t _value;
	};
}