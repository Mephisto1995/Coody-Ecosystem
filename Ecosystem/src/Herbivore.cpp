#include "Herbivore.h"
#include "World.h"

void Herbivore::Update(World& world)
{
	const HerbivoreRules& rules = world.GetRules().m_HerbivoreRules;

	LoseEnergy(rules.m_EnergyLoss);
	MoveRandomly(world, rules.m_MoveDistance);

	if (world.EatPlantAt(m_Position))
	{
		m_Energy += rules.m_EatGain;
	}

	if (m_Energy >= rules.m_ReproduceAt)
	{
		world.SpawnHerbivore(m_Position, rules.m_ChildEnergy);
		m_Energy = rules.m_ChildEnergy;
	}

	// Checked last: an herbivore that hits 0 can still survive by eating on arrival on a new cell
	CheckStarvationDeath();
}