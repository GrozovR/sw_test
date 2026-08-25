#pragma once

#include <cstdint>

namespace sw::features
{
	class Range
	{
	public:
		explicit Range(uint32_t value) :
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
