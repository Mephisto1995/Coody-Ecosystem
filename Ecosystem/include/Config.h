#pragma once

#include <string>

struct WorldRules
{
	int m_Width = 20;
	int m_Height = 20;
	int m_InitialPlants = 200;
	int m_InitialHerbivores = 20;
	int m_InitialCarnivores = 5;
};

struct PlantRules
{
	int m_InitialEnergy = 5;
	int m_EnergyGain = 1;
	int m_ReproduceAt = 10;
	int m_ChildEnergy = 5;
	int m_MaxPerCell = 5;
};

struct HerbivoreRules
{
	int m_InitialEnergy = 7;
	int m_EnergyLoss = 1;
	int m_MoveDistance = 1;
	int m_EatGain = 5;
	int m_ReproduceAt = 15;
	int m_ChildEnergy = 7;
};

struct CarnivoreRules
{
	int m_InitialEnergy = 30;
	int m_EnergyLoss = 1;
	int m_MoveDistance = 2;
	int m_EatGain = 8;
	int m_ReproducePeriod = 10; // ticks of own age
	int m_MinEnergyToReproduce = 16;
};

struct SimulationRules
{
	int m_Ticks = 100;
	unsigned m_Seed = 42;
};

struct Rules
{
	WorldRules m_WorldRules;
	PlantRules m_PlantRules;
	HerbivoreRules m_HerbivoreRules;
	CarnivoreRules m_CarnivoreRules;
	SimulationRules m_SimulationRules;
};

Rules LoadRules(const std::string& path);