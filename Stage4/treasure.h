#pragma once
#include "Box.h"
#include "gameobject.h"
#include <sgg/graphics.h>
#include "timer.h"

class Treasure : public Box, public GameObject {




	std::vector<Box> m_treasure;
	std::vector<std::string> m_treasure_names;
	const float m_treasure_size = 1.0f;

	graphics::Brush m_treasure_brush;
	graphics::Brush m_treasure_brush_debug;

	bool flag = false;
	bool one_time = true;
	// detect collisions
	void checkCollisionsWithTreasure();


public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	Treasure(std::string name) : GameObject(name) {}


};
