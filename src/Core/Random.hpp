#pragma once

#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

namespace sw::core
{
	class Random
	{
	public:
		explicit Random(uint32_t seed) :
				_engine(seed)
		{}

		template <typename T>
		const T& pick(const std::vector<T>& values)
		{
			assert(!values.empty());

			std::uniform_int_distribution<size_t> distribution(0, values.size() - 1);

			return values[distribution(_engine)];
		}

	private:
		std::mt19937 _engine;
	};
}
