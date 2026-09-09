#pragma once
#include "Box.h"
#include "gameobject.h"
#include <sgg/graphics.h>

class TreasureMap : public Box, public GameObject {




	std::vector<Box> m_treasuremaps;
	std::vector<std::string> m_treasuremap_names;
	const float m_treasuremaps_size = 0.5f;

	graphics::Brush m_treasuremaps_brush;
	graphics::Brush m_treasuremaps_brush_debug;


	
	// detect collisions
	void checkCollisionsWithTreasureMap();


public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	TreasureMap(std::string name) : GameObject(name) {}


};
