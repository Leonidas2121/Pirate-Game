#pragma once
#include "Box.h"
#include "gameobject.h"
#include <sgg/graphics.h>

class Key : public Box, public GameObject {




	std::vector<Box> m_key;
	std::vector<std::string> m_key_names;
	const float m_key_size = 0.5f;

	graphics::Brush m_key_brush;
	graphics::Brush m_key_brush_debug;




	// detect collisions
	void checkCollisionsWithKey();


public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	Key(std::string name) : GameObject(name) {}


};
