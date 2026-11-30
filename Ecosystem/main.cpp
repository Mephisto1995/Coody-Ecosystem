#include <filesystem>
#include <iostream>
#include <string>
#include "Config.h"
#include "World.h"

void PrintPopulation(const PopulationSummary& populationSummary, int tick)
{
    std::cout << "Tick " << tick
        << " | Plants: " << populationSummary.m_Plants
        << " | Herbivores: " << populationSummary.m_Herbivores
        << " | Carnivores: " << populationSummary.m_Carnivores << '\n';
}

int main(int argc, char* argv[]) 
{
    std::string configPath = "Config.json";
    if (argc > 1)
    {
        configPath = argv[1];
    }
    else if (!std::filesystem::exists(configPath))
    {
        configPath = (std::filesystem::path(argv[0]).parent_path() / "Config.json").string();
    }

    const Rules rules = LoadRules(configPath);
    World world(rules);

    std::cout << "Starting population\n";
    const PopulationSummary initialPopulation = world.GetPopulationSummary();
    PrintPopulation(initialPopulation, world.GetTick());

    std::cout << "\n======================================\n";

    for (int i = 0; i < rules.m_SimulationRules.m_Ticks; ++i)
    {
        world.Tick();
        const PopulationSummary populationSummary = world.GetPopulationSummary();
        PrintPopulation(populationSummary, world.GetTick());
    }

    std::cout << "======================================\n\n";

    std::cout << "Population after the simulation finishes\n";

    const PopulationSummary endSimulationPopulation = world.GetPopulationSummary();
    PrintPopulation(endSimulationPopulation, world.GetTick());

    return 0;
}