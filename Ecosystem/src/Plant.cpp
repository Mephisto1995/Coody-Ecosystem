#include "Plant.h"
#include "World.h"

void Plant::Update(World& world)
{
	const PlantRules& rules = world.GetRules().m_PlantRules;

	m_Energy += rules.m_EnergyGain;

	// If the cell is full, the plant skips reproducing and keeps its energy
	if (m_Energy >= rules.m_ReproduceAt && world.PlantCountAt(m_Position) < rules.m_MaxPerCell)
	{
		world.SpawnPlant(m_Position, rules.m_ChildEnergy);
		m_Energy = rules.m_ChildEnergy;
	}
}