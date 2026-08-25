#pragma once

namespace sw::core
{
	template <typename TContext, typename TSelf>
	class AbilityExecutor
	{
	public:
		AbilityExecutor(TContext& context, TSelf& self) :
				_context(context),
				_self(self)
		{}

		template <typename TAbility>
		bool operator()(TAbility& ability)
		{
			return ability.tryExecute(_context, _self);
		}

	private:
		TContext& _context;
		TSelf& _self;
	};
}
