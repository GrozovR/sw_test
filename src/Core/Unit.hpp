#pragma once

#include <tuple>
#include <type_traits>
#include <utility>

namespace sw::core
{
	template<typename... Ability>
	struct Abilities
	{
	};

	template<typename... Feature>
	struct Features
	{
	};

	template<typename Abilities, typename Features>
	class Unit;

	template<typename... Ability, typename... Feature>
	class Unit<Abilities<Ability...>, Features<Feature...>>
	{
	public:
		Unit() = default;

		Unit(Ability... a, Feature... f)
		: _abilities(std::move(a)...)
		, _features(std::move(f)...)
		{}

		template<typename T>
		static constexpr bool hasFeature = (std::is_same_v<T, Feature> || ...) ;

		template<typename T>
		T& getFeature()
		{
			static_assert(hasFeature<T>,"no such feature");
			return std::get<T>(_features);
		}

		template<typename T>
		const T& getFeature() const
		{
			static_assert(hasFeature<T>,"no such feature");
			return std::get<T>(_features);
		}

		template<typename T>
		static constexpr bool hasAbility = (std::is_same_v<T, Ability> || ...) ;

		template<typename T>
		T& getAbility()
		{
			static_assert(hasAbility<T>,"no such ability");
			return std::get<T>(_abilities);
		}

		template<typename V>
		bool visit_abilities(V& visitor)
		{
			return (visitor(std::get<Ability>(_abilities)) || ...);
		}


	private:
		std::tuple<Ability...> _abilities;
		std::tuple<Feature...> _features;
	};

	template <typename TArchetype, typename... TRequired>
	constexpr bool hasAllFeatures()
	{
		return (TArchetype::template hasFeature<TRequired> && ...);
	}
}

