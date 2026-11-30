#pragma once
#include "Entity.h"

class World;

class Animal : public Entity
{
public:
	using Entity::Entity; // same as writing Animal(const Cell& position, int energy) : Entity(position, energy)

protected:
	void LoseEnergy(int amount) { m_Energy -= amount; }
	void CheckStarvationDeath();
	void MoveRandomly(World& world, int distance);
};