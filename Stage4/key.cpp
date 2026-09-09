#include "key.h"
#include "player.h"
#include "util.h"

void Key::checkCollisionsWithKey()
{
	for (auto it = m_key.begin(); it != m_key.end(); ++it)
	{
		if (m_state->getPlayer()->intersectSideways(*it))
		{

			m_state->player_has_key = true;

			// Add sound event
			graphics::playSound(m_state->getFullAssetPath("keys-63004 (1).wav"), 0.1f);

			// Erase the key from the vector
			it = m_key.erase(it); // This erases the current element and returns the next iterator
			break; // Exit the loop after erasing one key
		}
	}
}


void Key::update(float dt)
{


	checkCollisionsWithKey();
	GameObject::update(dt);
}

void Key::draw()
{

	for (int i = 0; i < m_key.size(); i++)
	{


		Box& box = m_key[i];
		std::string& name = m_key_names[i];

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		m_key_brush.texture = m_state->getFullAssetPath(name);

		graphics::drawRect(x, y, m_key_size, m_key_size, m_key_brush);

		if (m_state->m_debugging)
			graphics::drawRect(x, y, m_key_size, m_key_size, m_key_brush_debug);
	}
}

void Key::init()
{

	m_key.push_back(Box(-13, 1.2, 0.1, 0.1));
	m_key_names.push_back("key.png");


	m_key_brush.outline_opacity = 0.0f;

	m_key_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_key_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_key_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);

}
