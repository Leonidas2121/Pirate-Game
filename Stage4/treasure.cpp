#include "treasure.h"
#include "player.h"
#include "util.h"
#include <iostream>

void Treasure::checkCollisionsWithTreasure()
{


	for (auto& treasure : m_treasure)
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectSideways(treasure))
		{
			if (m_state->player_has_key)
				flag = true;
			m_state->getPlayer()->m_pos_x += offset;

			
			m_state->getPlayer()->m_vx = 0.0f;
			break;
		}

	}


	for (auto& treasure : m_treasure)
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectDown(treasure))
		{
	
			m_state->getPlayer()->m_pos_x += offset;


			m_state->getPlayer()->m_vx = 0.0f;
			break;
		}

	}

}

void Treasure::update(float dt)
{

	checkCollisionsWithTreasure();
	GameObject::update(dt);

}
void Treasure::draw()
{
	for (int i = 0; i < m_treasure.size(); i++) {
		Box& box = m_treasure[i];
		std::string& name = m_treasure_names[i];

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		//int sprite = (int)fmod(fabs(100.0f - x * 9.0f), m_treasure_sprites.size());

		m_treasure_brush.texture = m_state->getFullAssetPath(name);

		if (flag) {
			m_treasure_brush.texture = m_state->getFullAssetPath("chest3.png");
			if (one_time) {
				one_time = false;
				m_state->you_win = true;  
			}
		}
			graphics::drawRect(x, y, 1.0f, 1.0f, m_treasure_brush);

		// Κανονικός κώδικας για τη σχεδίαση του θησαυρού

			
	}
}

void Treasure::init()
{
	// stage 1
	m_treasure.push_back(Box(30, 3, 1, 1));
	m_treasure_names.push_back("chest1.png");

	m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_treasure[0].m_pos_x;
	m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_treasure[0].m_pos_y;


	m_treasure_brush.fill_opacity = 1.0f;
	m_treasure_brush.outline_opacity = 0.0f;






	SETCOLOR(m_treasure_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_treasure_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);



	// Adjust width for finer collision detection
	m_width = 0.5f;

}
