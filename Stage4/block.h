#pragma once
#include "Box.h"
#include "gameobject.h"
#include <sgg/graphics.h>

class Block : public Box, public GameObject {

	


	std::vector<Box> m_blocks;
	std::vector<std::string> m_block_names;
	const float m_block_size = 1.0f;

	graphics::Brush m_block_brush;
	graphics::Brush m_block_brush_debug;

	// detect collisions
	void checkCollisionsWithBlocks();
	void checkDeletes();

public:

	

	void update(float dt) override;
	void draw() override;
	void init() override;

	Block(std::string name) : GameObject(name) {}



};
