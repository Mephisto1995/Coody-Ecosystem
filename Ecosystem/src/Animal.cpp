#include "Animal.h"
#include "World.h"
#include <random>
#include <vector>

void Animal::CheckStarvationDeath()
{
	if (m_Energy <= 0)
	{
		Kill();
	}
}

void Animal::MoveRandomly(World& world, int distance)
{
	const std::vector<Cell> options = world.CellsAtDistance(m_Position, distance);
	if (options.empty())
	{
		return;
	}

	std::uniform_int_distribution<size_t> pick(0, options.size() - 1);
	m_Position = options[pick(world.Rng())];
}