#include "spike.h"
#include "player.h"
#include "util.h"


void Spike::checkCollisionsWithSpikes()
{
	for (auto& spikes : m_spikes){
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectDown(spikes)){

			if (m_state->getHeart3()->situation < 2)
				m_state->getHeart3()->situation++;
			else if (m_state->getHeart2()->situation < 2)
				m_state->getHeart2()->situation++;
			else if (m_state->getHeart1()->situation < 2)
				m_state->getHeart1()->situation++;

			if (m_state->getHeart1()->situation == 2)
				m_state->zero_heart = true;

			m_state->getPlayer()->m_pos_y += offset;

			// add sound event
			graphics::playSound(m_state->getFullAssetPath("Losing sound effect.wav"), 1.0f);

			m_state->getPlayer()->m_vy = 0.0f;
			if (m_state->player_has_key || m_state->player_has_map) {
				m_state->getPlayer()->teleport(-12.0f, 3.0f);
			}
			else {
				m_state->getPlayer()->teleport(-12.0f, 9.0f);
			}
			break;
		}
	}
	
}

void Spike::update(float dt)
{
	checkCollisionsWithSpikes();

	GameObject::update(dt);
}

void Spike::draw()
{
	for (int i = 0; i < m_spikes.size(); i++)
	{


		Box& box = m_spikes[i];
		std::string& name = m_spike_names[i];

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		m_spike_brush.texture = m_state->getFullAssetPath(name);

		graphics::drawRect(x, y, m_spike_size, m_spike_size, m_spike_brush);

		if (m_state->m_debugging)
			graphics::drawRect(x, y, m_spike_size, m_spike_size, m_spike_brush_debug);
	}
}

void Spike::init()
{
	m_spikes.push_back(Box(-9, 10, 1, 0));
	m_spikes.push_back(Box(-8, 10, 1, 0));

	m_spikes.push_back(Box(-3, 10, 1, 1));
	m_spikes.push_back(Box(-2, 10, 1, 1));
	m_spikes.push_back(Box(-1, 10, 1, 1));
	m_spikes.push_back(Box(0, 10, 1, 1));
	m_spikes.push_back(Box(1, 10, 1, 1));
	m_spikes.push_back(Box(2, 10, 1, 1));
	m_spikes.push_back(Box(3, 10, 1, 1));
	m_spikes.push_back(Box(4, 10, 1, 1));
	m_spikes.push_back(Box(5, 10, 1, 1));
	m_spikes.push_back(Box(6, 10, 1, 1));
	m_spikes.push_back(Box(7, 10, 1, 1));
	m_spikes.push_back(Box(8, 10, 1, 1));
	m_spikes.push_back(Box(9, 10, 1, 1));

	m_spikes.push_back(Box(10, 10, 1, 1));
	m_spikes.push_back(Box(11, 10, 1, 1));


	m_spikes.push_back(Box(20, 10, -1, -1));
	m_spikes.push_back(Box(21, 10, 1, 1));

	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");
	m_spike_names.push_back("2430691-middle(1).png");


	m_spike_brush.outline_opacity = 0.0f;
	m_spike_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_spike_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_spike_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);

}
