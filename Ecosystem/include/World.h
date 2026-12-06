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
	bool IsCellInsideWorldBounds(const Cell& cell) const;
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

	// Which plants exist in the world?
	// Index lookup by cell: m_PlantIndicesByCell[ToIndex(cell)]
	std::vector<Plant> m_Plants;

	// Which herbivores exist in the world?
	// Index lookup by cell: m_HerbivoreIndicesByCell[ToIndex(cell)]
	std::vector<Herbivore> m_Herbivores;

	// Which carnivores exist in the world?
	// No index lookup by cell: nothing eats carnivores, so they're only iterated
	std::vector<Carnivore> m_Carnivores;

	// Which plants were born this phase? (moved into m_Plants once the phase ends)
	std::vector<Plant> m_PendingPlants;

	// Which herbivores were born this phase? (moved into m_Herbivores once the phase ends)
	std::vector<Herbivore> m_PendingHerbivores;

	// Which carnivores were born this phase? (moved into m_Carnivores once the phase ends)
	std::vector<Carnivore> m_PendingCarnivores;

	// Which plants are in a given cell? (indices into m_Plants)
	std::vector<std::vector<int>> m_PlantIndicesByCell;

	// How many plants are in a given cell?
	std::vector<int> m_PlantsCountInCell;

	// Which herbivores are in a given cell? (indices into m_Herbivores)
	std::vector<std::vector<int>> m_HerbivoreIndicesByCell;
};