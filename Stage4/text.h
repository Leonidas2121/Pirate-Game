#pragma once
#include "gameobject.h"
#include <sgg/graphics.h>

class Text : public GameObject {

	std::vector<std::string> m_text_names;

	graphics::Brush m_text_brush;
	graphics::Brush m_text_brush2;
	graphics::Brush m_text_brush_debug;
	const float m_text_size = 2.0f;
	//float m_x;
	//float m_y;

	char info[10];
	int m_sound_played = 0;
	
public:
	void update(float dt) override;
	void draw() override;
	void init() override;
	Text(std::string name) : GameObject(name)  {}


};
