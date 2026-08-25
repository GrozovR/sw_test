#include "Engine.hpp"

#include <IO/Commands/CreateMap.hpp>
#include <IO/Commands/March.hpp>
#include <IO/Commands/SpawnHunter.hpp>
#include <IO/Commands/SpawnSwordsman.hpp>
#include <IO/System/CommandParser.hpp>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char** argv)
{
	using namespace sw;

	try
	{
		if (argc != 2)
		{
			throw std::runtime_error("Error: No file specified in command line argument");
		}

		std::ifstream file(argv[1]);
		if (!file)
		{
			throw std::runtime_error("Error: File not found - " + std::string(argv[1]));
		}

		Engine engine;

		io::CommandParser parser;
		parser.add<io::CreateMap>([&engine](auto command) { engine.onCreateMap(command); })
			.add<io::SpawnSwordsman>([&engine](auto command) { engine.onSpawnSwordsman(command); })
			.add<io::SpawnHunter>([&engine](auto command) { engine.onSpawnHunter(command); })
			.add<io::March>([&engine](auto command) { engine.onMarch(command); });

		parser.parse(file);
		engine.run();
	}
	catch (const std::exception& error)
	{
		std::cerr << error.what() << std::endl;
		return 1;
	}

	return 0;
}
