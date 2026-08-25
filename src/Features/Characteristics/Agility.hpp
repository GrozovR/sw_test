#pragma once

#include <cstdint>

namespace sw::features
{
	class Agility
	{
	public:
		explicit Agility(uint32_t value) :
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
