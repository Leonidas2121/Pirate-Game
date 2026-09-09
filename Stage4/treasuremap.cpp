#include "treasuremap.h"
#include "player.h"
#include "util.h"

void TreasureMap::checkCollisionsWithTreasureMap()
{
	for (auto it = m_treasuremaps.begin(); it != m_treasuremaps.end(); ++it)
	{
		if (m_state->getPlayer()->intersectSideways(*it))
		{
			if (m_treasuremaps.size() == 2)
				m_state->player_has_map = true;
			else if (m_treasuremaps.size() == 1)
				m_treasuremap_names[1] = "treasuremap2.png";
			// Add sound event
			graphics::playSound(m_state->getFullAssetPath("paper-collect-3-186600.wav"), 1.5f);

			// Erase the key from the vector
			it = m_treasuremaps.erase(it); // This erases the current element and returns the next iterator
			break; // Exit the loop after erasing one key
		}
	}

}

void TreasureMap::update(float dt)
{
	checkCollisionsWithTreasureMap();
	GameObject::update(dt);
}

void TreasureMap::draw()
{

	if (!m_treasuremaps.empty() && (m_state->statment == 3)&& !m_state->player_has_map) {
		Box& box = m_treasuremaps[0];
		std::string& name = m_treasuremap_names[0];

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		m_treasuremaps_brush.texture = m_state->getFullAssetPath(name);

		graphics::drawRect(x, y, m_treasuremaps_size * 2.0f, m_treasuremaps_size * 2.0f, m_treasuremaps_brush);

		if (m_state->m_debugging)
			graphics::drawRect(x, y, m_treasuremaps_size * 2.0f, m_treasuremaps_size * 2.0f, m_treasuremaps_brush_debug);
	}
	if (!m_treasuremaps.empty() && (m_state->statment == 6) && m_state->player_has_map) {
		Box& box = m_treasuremaps[0];
		std::string& name = m_treasuremap_names[0];

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		m_treasuremaps_brush.texture = m_state->getFullAssetPath(name);

		graphics::drawRect(x, y, m_treasuremaps_size * 2.0f, m_treasuremaps_size * 2.0f, m_treasuremaps_brush);

		if (m_state->m_debugging)
			graphics::drawRect(x, y, m_treasuremaps_size * 2.0f, m_treasuremaps_size * 2.0f, m_treasuremaps_brush_debug);
	}


	if (m_state->player_has_map) {


		m_treasuremaps_brush.texture = m_state->getFullAssetPath(m_treasuremap_names[0]);
		graphics::drawRect(m_state->getCanvasWidth() / 1.1f, m_state->getCanvasHeight() / 1.1f, m_treasuremaps_size * 1.2f, m_treasuremaps_size * 1.2f, m_treasuremaps_brush);

		std::string& name = m_treasuremap_names[1];
		m_treasuremaps_brush.texture = m_state->getFullAssetPath(name);
		// Ορίζουμε έναν διακόπτη για τον ήχο
		static bool playmusic = true;

		// Έλεγχος αν το M πατιέται
		if (graphics::getKeyState(graphics::SCANCODE_M) && m_state->player_has_map  && !m_state->you_win && !m_state->zero_heart) {
			graphics::drawRect(m_state->getCanvasWidth() / 2.0, m_state->getCanvasHeight() / 2.0f, m_treasuremaps_size * 8.0f, m_treasuremaps_size * 8.0f, m_treasuremaps_brush);
			if (playmusic) {
				graphics::playSound(m_state->getFullAssetPath("paper-collect-3-186600.wav"), 1.5f);
				playmusic = false; // Απενεργοποίηση του διακόπτη
			}
		}
		else {
			// Αν το M δεν πατιέται, επαναφέρουμε τον διακόπτη
			playmusic = true;
		}
	}


}

void TreasureMap::init()
{
	m_treasuremaps.push_back(Box(-17, 3, 0.1, 0.1));
	m_treasuremaps.push_back(Box(32, 9, 0.1, 0.1));
	m_treasuremap_names.push_back("pirate-map-roll-free-vector.png");
	m_treasuremap_names.push_back("treasuremap1.png");


	m_treasuremaps_brush.outline_opacity = 0.0f;

	m_treasuremaps_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_treasuremaps_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_treasuremaps_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);
}
