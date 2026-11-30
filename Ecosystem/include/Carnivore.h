#pragma once
#include "Animal.h"

class Carnivore final : public Animal
{
public:
	Carnivore(const Cell& position, int energy, int age = 0)
		: Animal(position, energy), m_Age(age) {}

	void Update(World& world) override;

private:
	int m_Age = 0;
};