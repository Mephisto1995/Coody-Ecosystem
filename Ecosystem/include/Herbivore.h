#pragma once
#include "Animal.h"

class Herbivore final : public Animal
{
public:
	using Animal::Animal;
	void Update(World& world) override;
};