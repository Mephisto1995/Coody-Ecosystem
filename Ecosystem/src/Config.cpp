#include "Config.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace
{
	template <typename T>
	void Read(const json& section, const char* key, T& field)
	{
		field = section.value(key, field);
	}

	const json& Section(const json& root, const char* name)
	{
		static const json empty = json::object();
		auto it = root.find(name);
		return (it != root.end() && it->is_object()) ? *it : empty;
	}

	void Sanitize(Rules& rules)
	{
		WorldRules& worldRules = rules.m_WorldRules;
		worldRules.m_Width = std::max(1, worldRules.m_Width);
		worldRules.m_Height = std::max(1, worldRules.m_Height);
		worldRules.m_InitialPlants = std::max(0, worldRules.m_InitialPlants);
		worldRules.m_InitialHerbivores = std::max(0, worldRules.m_InitialHerbivores);
		worldRules.m_InitialCarnivores = std::max(0, worldRules.m_InitialCarnivores);

		PlantRules& plantRules = rules.m_PlantRules;
		plantRules.m_ReproduceAt = std::max(1, plantRules.m_ReproduceAt);
		plantRules.m_ChildEnergy = std::min(plantRules.m_ChildEnergy, plantRules.m_ReproduceAt - 1);
		plantRules.m_MaxPerCell = std::max(1, plantRules.m_MaxPerCell);

		HerbivoreRules& herbivoreRules = rules.m_HerbivoreRules;
		herbivoreRules.m_MoveDistance = std::max(0, herbivoreRules.m_MoveDistance);
		herbivoreRules.m_ReproduceAt = std::max(1, herbivoreRules.m_ReproduceAt);
		herbivoreRules.m_ChildEnergy = std::min(herbivoreRules.m_ChildEnergy, herbivoreRules.m_ReproduceAt - 1);

		CarnivoreRules& carnivoreRules = rules.m_CarnivoreRules;
		carnivoreRules.m_MoveDistance = std::max(0, carnivoreRules.m_MoveDistance);
		carnivoreRules.m_ReproducePeriod = std::max(1, carnivoreRules.m_ReproducePeriod);

		rules.m_SimulationRules.m_Ticks = std::max(0, rules.m_SimulationRules.m_Ticks);
	}
}

Rules LoadRules(const std::string& path)
{
	Rules rules;

	std::ifstream file(path);
	if (!file)
	{
		std::cerr << "Config '" << path << "' not found, using defaults.\n";
		return rules;
	}

	json root;
	try 
	{
		root = json::parse(file);

		const json& world = Section(root, "World");
		Read(world, "Width", rules.m_WorldRules.m_Width);
		Read(world, "Height", rules.m_WorldRules.m_Height);
		Read(world, "InitialPlants", rules.m_WorldRules.m_InitialPlants);
		Read(world, "InitialHerbivores", rules.m_WorldRules.m_InitialHerbivores);
		Read(world, "InitialCarnivores", rules.m_WorldRules.m_InitialCarnivores);

		const json& plant = Section(root, "Plant");
		Read(plant, "InitialEnergy", rules.m_PlantRules.m_InitialEnergy);
		Read(plant, "EnergyGain", rules.m_PlantRules.m_EnergyGain);
		Read(plant, "ReproduceAt", rules.m_PlantRules.m_ReproduceAt);
		Read(plant, "ChildEnergy", rules.m_PlantRules.m_ChildEnergy);
		Read(plant, "MaxPerCell", rules.m_PlantRules.m_MaxPerCell);

		const json& herbivore = Section(root, "Herbivore");
		Read(herbivore, "InitialEnergy", rules.m_HerbivoreRules.m_InitialEnergy);
		Read(herbivore, "EnergyLoss", rules.m_HerbivoreRules.m_EnergyLoss);
		Read(herbivore, "MoveDistance", rules.m_HerbivoreRules.m_MoveDistance);
		Read(herbivore, "EatGain", rules.m_HerbivoreRules.m_EatGain);
		Read(herbivore, "ReproduceAt", rules.m_HerbivoreRules.m_ReproduceAt);
		Read(herbivore, "ChildEnergy", rules.m_HerbivoreRules.m_ChildEnergy);

		const json& carnivore = Section(root, "Carnivore");
		Read(carnivore, "InitialEnergy", rules.m_CarnivoreRules.m_InitialEnergy);
		Read(carnivore, "EnergyLoss", rules.m_CarnivoreRules.m_EnergyLoss);
		Read(carnivore, "MoveDistance", rules.m_CarnivoreRules.m_MoveDistance);
		Read(carnivore, "EatGain", rules.m_CarnivoreRules.m_EatGain);
		Read(carnivore, "ReproducePeriod", rules.m_CarnivoreRules.m_ReproducePeriod);
		Read(carnivore, "MinEnergyToReproduce", rules.m_CarnivoreRules.m_MinEnergyToReproduce);

		const json& simulation = Section(root, "Simulation");
		Read(simulation, "Ticks", rules.m_SimulationRules.m_Ticks);
		Read(simulation, "Seed", rules.m_SimulationRules.m_Seed);

		Sanitize(rules);
	}
	catch (const json::exception& e)
	{
		std::cerr << "Config error: " << e.what() << ", using defaults.\n";
		return Rules{};
	}

	return rules;
}