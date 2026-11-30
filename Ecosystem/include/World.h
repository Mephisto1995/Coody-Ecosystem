#pragma once
#include <random>
#include <vector>

#include "Cell.h"
#include "Config.h"
#include "Plant.h"
#include "Herbivore.h"
#include "Carnivore.h"

struct PopulationSummary
{
	int m_Plants = 0;
	int m_Herbivores = 0;
	int m_Carnivores = 0;
};

class World
{
public:
	explicit World(const Rules& rules);

	void Tick();
	PopulationSummary GetPopulationSummary() const;
	int GetTick() const { return m_Tick; }

	/* Methods used by entities in Update() */
	const Rules& GetRules() const { return m_Rules; }
	std::mt19937& Rng() { return m_Rng; }
	bool IsInside(const Cell& cell) const;
	std::vector<Cell> CellsAtDistance(Cell center, int distance) const;

	int PlantCountAt(const Cell& cell) const;
	bool EatPlantAt(const Cell& cell);
	bool EatHerbivoreAt(const Cell& cell);

	void SpawnPlant(const Cell& cell, int energy);
	void SpawnHerbivore(const Cell& cell, int energy);
	void SpawnCarnivore(const Cell& cell, int energy);

private:
	int ToIndex(const Cell& cell) const { return cell.m_Y * m_Width + cell.m_X; }
	Cell RandomCell();
	void Populate();
	void RebuildPlantTable();
	void RebuildHerbivoreTable();

private:
	Rules m_Rules;
	int m_Width = 0;
	int m_Height = 0;
	int m_Tick = 0;
	std::mt19937 m_Rng;

	std::vector<Plant> m_Plants;
	std::vector<Herbivore> m_Herbivores;
	std::vector<Carnivore> m_Carnivores;

	std::vector<Plant> m_PendingPlants;
	std::vector<Herbivore> m_PendingHerbivores;
	std::vector<Carnivore> m_PendingCarnivores;

	std::vector<std::vector<int>> m_PlantIndicesByCell;
	std::vector<int> m_PlantCountByCell;
	std::vector<std::vector<int>> m_HerbivoreIndicesByCell;
};