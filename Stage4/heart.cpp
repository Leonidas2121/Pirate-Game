#include "heart.h"
#include "util.h"

void Heart::changeHeart()
{

	{
		if (situation == 1) {
			m_heart_names[0] = "heart2.png";
		}
		else if (situation == 2) {
			m_heart_names[0] = "heart3.png";
		}
	}

}

void Heart::update(float dt)
{
	changeHeart();
	if ((m_state->getHeart1()->situation == 1)) {
		graphics::playSound(m_state->getFullAssetPath("Best Heartbeat Sound Short  Heartbeat Getting Faster No Copyright  Slow to Fast Heartbeat Download (mp3cut.net).wav"), 1.0f);
	}
	GameObject::update(dt);
}

void Heart::draw()
{

		for (int i = 0; i < m_heart_names.size(); ++i) {
			std::string& name = m_heart_names[i];


			m_heart_brush.texture = m_state->getFullAssetPath(name);

			graphics::drawRect(m_x, m_y, m_heart_size * 0.5f, m_heart_size * 0.5f, m_heart_brush);

			if (m_state->m_debugging)
				graphics::drawRect(m_x, m_y, m_heart_size * 0.5f, m_heart_size * 0.5f, m_heart_brush_debug);
		}
	
		
}

void Heart::init()
{

	m_heart_names.push_back("heart1.png");


	m_heart_brush.outline_opacity = 0.0f;
	m_heart_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_heart_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_heart_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);

}
