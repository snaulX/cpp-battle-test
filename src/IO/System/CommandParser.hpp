#pragma once

#include "Details/CommandParserVisitor.hpp"

#include <functional>
#include <sstream>
#include <string>

namespace sw::io
{
	template<typename T>
	concept IsCommand = requires(T t)
	{
		{ t.Name };
		t.visit(std::declval<CommandParserVisitor&>());
	};

	class CommandParser
	{
	public:
		template <class TCommandData>
		void add(std::function<void(TCommandData)> handler)
		{
			static_assert(IsCommand<TCommandData>, "Command must has Name field and 'visit' method");

			std::string commandName = TCommandData::Name;
			auto [it, inserted] = _commands.emplace(
					commandName,
					[handler = std::move(handler)](std::istream& stream)
					{
						TCommandData data;
						CommandParserVisitor visitor(stream);
						data.visit(visitor);
						handler(std::move(data));
					});
			if (!inserted)
			{
				throw std::runtime_error("Command already exists: " + commandName);
			}
		}

		void parse(std::istream& stream);

	private:
		std::unordered_map<std::string, std::function<void(std::istream&)>> _commands;
	};
}
