#include "Carnivore.h"
#include "World.h"

void Carnivore::Update(World& world)
{
	const CarnivoreRules& rules = world.GetRules().m_CarnivoreRules;

	++m_Age;
	LoseEnergy(rules.m_EnergyLoss);
	MoveRandomly(world, rules.m_MoveDistance);

	if (world.EatHerbivoreAt(m_Position))
	{
		m_Energy += rules.m_EatGain;
	}

	const bool isReproductionTick = rules.m_ReproducePeriod > 0 && m_Age % rules.m_ReproducePeriod == 0;
	if (isReproductionTick && m_Energy >= rules.m_MinEnergyToReproduce)
	{
		const int childEnergy = m_Energy / 2;
		m_Energy -= childEnergy;
		world.SpawnCarnivore(m_Position, childEnergy);
	}

	CheckStarvationDeath();
}