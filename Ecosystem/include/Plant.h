#pragma once
#include "Entity.h"

class Plant final : public Entity
{
public:
	using Entity::Entity;
	void Update(World& world) override;
};