#pragma once
#include "Box.h"
#include "gameobject.h"
#include <sgg/graphics.h>

class Branch : public Box, public GameObject {

	std::vector<Box> m_branches;
	std::vector<std::string> m_branch_names;
	const float m_branch_size = 1.0f;

	graphics::Brush m_branch_brush;
	graphics::Brush m_branch_brush_debug;



	// detect collisions
	void checkCollisionsWithBranch();


public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	Branch(std::string name) : GameObject(name) {}


};