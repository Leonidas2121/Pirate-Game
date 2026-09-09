#include "teleportgate.h"
#include "player.h"
#include "util.h"

void TeleportGate::checkCollisionsWithTeleportGates()
{

	/*
	for (auto& box : m_blocks)
	{
		if (m_state->getPlayer()->intersect(box))
			printf("*");
	}
	*/

	for (auto& teleport : m_teleportgates)
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectSideways(teleport))
		{
			m_state->getPlayer()->m_pos_x += offset;

			graphics::playSound(m_state->getFullAssetPath("transition-futuristic-teleport-121420.wav"), 0.8f);

			m_state->getPlayer()->m_vx = 0.0f;

			m_state->getPlayer()->teleport(-11.0f, 1.0f);
			break;
		}

	}
}



void TeleportGate::update(float dt)
{
	checkCollisionsWithTeleportGates();

	GameObject::update(dt);
}

void TeleportGate::draw()
{

	for (int i = 0; i < m_teleportgates.size(); i++)
	{


		Box& box = m_teleportgates[i];
		std::string& name = m_teleportgate_names[i];

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		m_teleportgates_brush.texture = m_state->getFullAssetPath(name);

		graphics::drawRect(x, y, m_teleportgates_size, m_teleportgates_size, m_teleportgates_brush);

		if (m_state->m_debugging)
			graphics::drawRect(x, y, m_teleportgates_size, m_teleportgates_size, m_teleportgates_brush_debug);
	}
}

void TeleportGate::init()
{
	m_teleportgates.push_back(Box(17, 11, 0.0, 0.0));
	m_teleportgate_names.push_back("da6d94edc7df19815ee9a1ecc8bbd983(1).png");

	m_teleportgates_brush.outline_opacity = 0.0f;
	m_teleportgates_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_teleportgates_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_teleportgates_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);
}

