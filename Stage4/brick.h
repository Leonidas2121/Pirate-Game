#pragma once
#include "Box.h"
#include "gameobject.h"
#include <list>
#include <sgg/graphics.h>

class Brick : public Box, public GameObject {




	std::list<Box> m_bricks;
	std::vector<std::string> m_brick_names;
	const float m_brick_size = 1.0f;

	graphics::Brush m_brick_brush;
	graphics::Brush m_brick_brush_debug;

	float m_bvx = 1;
	//float m_bvy = 1;



	// detect collisions
	void checkCollisionsWithBricks();
	void moveBrick(float dt);

public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	Brick(std::string name) : GameObject(name) {}


};
