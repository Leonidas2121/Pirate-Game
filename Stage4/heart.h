#pragma once
#include "gameobject.h"
#include <sgg/graphics.h>

class Heart : public GameObject {

	std::vector<std::string> m_heart_names;
	const float m_heart_size = 1.0f;

	graphics::Brush m_heart_brush;
	graphics::Brush m_heart_brush_debug;

	float m_x;
	float m_y;



	void changeHeart();

public:
	int situation = 0;
	void update(float dt) override;
	void draw() override;
	void init() override;

	Heart(std::string name,float x,float y) : GameObject(name),m_x(x),m_y(y) {}


};
