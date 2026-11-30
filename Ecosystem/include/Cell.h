#pragma once
struct Cell
{
	int m_X = 0;
	int m_Y = 0;

	bool operator==(const Cell&) const = default;
};