#pragma once
#include "Cell.h"

class World;

class Entity
{
public:
	Entity(const Cell& position, int energy);
	virtual ~Entity() = default;

	virtual void Update(World& world) = 0;

	Cell GetPosition() const { return m_Position; }
	int GetEnergy() const { return m_Energy; }
	bool IsAlive() const { return m_Alive; }
	void Kill() { m_Alive = false; }

protected:
	Cell m_Position;
	int m_Energy = 0;
	bool m_Alive = true;
};