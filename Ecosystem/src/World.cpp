#include "World.h"

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstdlib>
#include <iterator>
#include <ranges>

namespace
{
	template <std::derived_from<Entity> T>
	void UpdateAll(std::vector<T>& entities, World& world)
	{
		for (T& entity : entities)
		{
			if (entity.IsAlive())
			{
				entity.Update(world);
			}
		}
	}

	template <typename T>
	void MergePending(std::vector<T>& live, std::vector<T>& pending)
	{
		live.insert(live.end(), std::make_move_iterator(pending.begin()), std::make_move_iterator(pending.end()));
		pending.clear();
	}

	template <typename T>
	void RemoveDead(std::vector<T>& entities)
	{
		std::erase_if(entities, [](const T& e) {return !e.IsAlive(); });
	}
}

World::World(const Rules& rules) : 
	m_Rules(rules)
	, m_Width(rules.m_WorldRules.m_Width)
	, m_Height(rules.m_WorldRules.m_Height)
	, m_Rng(rules.m_SimulationRules.m_Seed)
	, m_PlantIndicesByCell(m_Width * m_Height)
	, m_PlantsCountInCell(m_Width * m_Height, 0)
	, m_HerbivoreIndicesByCell(m_Width* m_Height)
{
	Populate();
}

void World::Populate()
{
	const WorldRules& worldRules = m_Rules.m_WorldRules;
	const PlantRules& plantRules = m_Rules.m_PlantRules;

	// Capping how many plants can be in-world
	const int capacity = m_Width * m_Height * plantRules.m_MaxPerCell;
	const int plantsToPlace = std::min(worldRules.m_InitialPlants, capacity);

	while (static_cast<int>(m_Plants.size()) < plantsToPlace)
	{
		const Cell cell = RandomCell();
		int& plantsCountInThatCell = m_PlantsCountInCell[ToIndex(cell)];

		if (plantsCountInThatCell < plantRules.m_MaxPerCell)
		{
			m_Plants.emplace_back(cell, plantRules.m_InitialEnergy);
			++plantsCountInThatCell;
		}
	}

	for (int i = 0; i < worldRules.m_InitialHerbivores; ++i)
	{
		m_Herbivores.emplace_back(RandomCell(), m_Rules.m_HerbivoreRules.m_InitialEnergy);
	}

	// Random starting age so that the first carnivores don't all reproduce on the same tick
	std::uniform_int_distribution<int> startAge(0, m_Rules.m_CarnivoreRules.m_ReproducePeriod - 1);

	for (int i = 0; i < worldRules.m_InitialCarnivores; ++i)
	{
		m_Carnivores.emplace_back(RandomCell(), m_Rules.m_CarnivoreRules.m_InitialEnergy, startAge(m_Rng));
	}
}

void World::Tick()
{
	// 1. Plants
	// Shuffling the m_Plants vector so that the order in which plants are acted upon is randomized, so it's never m_Plants[0] always first.
	std::shuffle(m_Plants.begin(), m_Plants.end(), m_Rng);
	RebuildPlantTable();
	UpdateAll(m_Plants, *this);
	MergePending(m_Plants, m_PendingPlants);

	// 2. Herbivores (new plants are edible)
	RebuildPlantTable();
	// Shuffling the m_Herbivores vector so that the order in which herbivores are acted upon is randomized, so it's never m_Herbivores[0] always first.
	std::shuffle(m_Herbivores.begin(), m_Herbivores.end(), m_Rng);
	UpdateAll(m_Herbivores, *this);
	MergePending(m_Herbivores, m_PendingHerbivores);

	// 3. Carnivores (herbivores are now edible)
	RebuildHerbivoreTable();
	// Shuffling the m_Carnivores vector so that the order in which carnivores are acted upon is randomized, so it's never m_Carnivores[0] always first.
	std::shuffle(m_Carnivores.begin(), m_Carnivores.end(), m_Rng);
	UpdateAll(m_Carnivores, *this);
	MergePending(m_Carnivores, m_PendingCarnivores);

	// 4. Cleaning up the dead
	RemoveDead(m_Plants);
	RemoveDead(m_Herbivores);
	RemoveDead(m_Carnivores);

	++m_Tick;
}

PopulationSummary World::GetPopulationSummary() const
{
	// Valid between ticks: dead entities have been swept out.
	return 
	{ 
		static_cast<int>(m_Plants.size()),
		static_cast<int>(m_Herbivores.size()),
		static_cast<int>(m_Carnivores.size()) 
	};
}

bool World::IsCellInsideWorldBounds(const Cell& cell) const
{
	return cell.m_X >= 0 && 
		cell.m_X < m_Width && 
		cell.m_Y >= 0 && 
		cell.m_Y < m_Height;
}

std::vector<Cell> World::CellsAtDistance(Cell center, int distance) const
{
	std::vector<Cell> result;

	for (int dy = -distance; dy <= distance; ++dy)
	{
		for (int dx = -distance; dx <= distance; ++dx)
		{
			if (std::max(std::abs(dx), std::abs(dy)) != distance)
			{
				continue;
			}

			const Cell cell{ center.m_X + dx, center.m_Y + dy };

			// Just skip out-of-grid cells
			if (IsCellInsideWorldBounds(cell))
			{
				result.push_back(cell);
			}
		}
	}

	return result;
}

int World::PlantCountAt(const Cell& cell) const
{
	return m_PlantsCountInCell[ToIndex(cell)];
}

bool World::EatPlantAt(const Cell& cell)
{
	const int cellIndex = ToIndex(cell);
	for (int plantIndex : m_PlantIndicesByCell[cellIndex])
	{
		Plant& plant = m_Plants[plantIndex];
		if (plant.IsAlive())
		{
			plant.Kill();
			--m_PlantsCountInCell[cellIndex];
			return true;
		}
	}

	return false;
}

bool World::EatHerbivoreAt(const Cell& cell)
{
	for (int herbivoreIndex : m_HerbivoreIndicesByCell[ToIndex(cell)])
	{
		Herbivore& herbivore = m_Herbivores[herbivoreIndex];
		if (herbivore.IsAlive())
		{
			herbivore.Kill();
			return true;
		}
	}

	return false;
}

void World::SpawnPlant(const Cell& cell, int energy)
{
	assert(IsCellInsideWorldBounds(cell));
	m_PendingPlants.emplace_back(cell, energy);

	// Counting it now, so the cap holds within the same tick
	++m_PlantsCountInCell[ToIndex(cell)];
}

void World::SpawnHerbivore(const Cell& cell, int energy)
{
	assert(IsCellInsideWorldBounds(cell));
	m_PendingHerbivores.emplace_back(cell, energy);
}

void World::SpawnCarnivore(const Cell& cell, int energy)
{
	assert(IsCellInsideWorldBounds(cell));
	m_PendingCarnivores.emplace_back(cell, energy);
}

Cell World::RandomCell()
{
	std::uniform_int_distribution<int> x(0, m_Width - 1);
	std::uniform_int_distribution<int> y(0, m_Height - 1);
	return { x(m_Rng), y(m_Rng) };
}

void World::RebuildPlantTable()
{
	for (auto& cell : m_PlantIndicesByCell)
	{
		cell.clear();
	}
	std::ranges::fill(m_PlantsCountInCell, 0);

	for (int i = 0; i < static_cast<int>(m_Plants.size()); ++i)
	{
		if (!m_Plants[i].IsAlive())
		{
			continue;
		}

		const int cellIndex = ToIndex(m_Plants[i].GetPosition());
		m_PlantIndicesByCell[cellIndex].push_back(i);
		++m_PlantsCountInCell[cellIndex];
	}
}

void World::RebuildHerbivoreTable()
{
	for (auto& cell : m_HerbivoreIndicesByCell)
	{
		cell.clear();
	}

	for (int i = 0; i < static_cast<int>(m_Herbivores.size()); ++i)
	{
		if (m_Herbivores[i].IsAlive())
		{
			m_HerbivoreIndicesByCell[ToIndex(m_Herbivores[i].GetPosition())].push_back(i);
		}
	}
}