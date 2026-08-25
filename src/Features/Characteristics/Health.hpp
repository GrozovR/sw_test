#pragma once

#include <cstdint>

namespace sw::features
{
	class Health
	{
	public:
		explicit Health(uint32_t value) :
				_value(value)
		{}

		bool isAlive() const
		{
			return _value > 0;
		}

		uint32_t value() const
		{
			return _value;
		}

		void takeDamage(uint32_t amount)
		{
			_value = (amount >= _value) ? 0 : _value - amount;
		}

	private:
		uint32_t _value;
	};

	struct Alive
	{
		template <typename TUnit>
		bool operator()(const TUnit& unit) const
		{
			return unit.template getFeature<Health>().isAlive();
		}
	};
}
