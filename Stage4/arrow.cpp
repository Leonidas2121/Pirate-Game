#include "arrow.h"
#include "player.h"
#include "util.h"


void Arrow::checkCollisionsWithArrows()
{
	for (auto it = m_arrows.begin(); it != m_arrows.end(); ++it) {
		if (m_state->getPlayer()->intersect(*it)) {

			if (m_state->getHeart3()->situation < 2)
				m_state->getHeart3()->situation++;
			else if (m_state->getHeart2()->situation < 2)
				m_state->getHeart2()->situation++;
			else if (m_state->getHeart1()->situation < 2)
				m_state->getHeart1()->situation++;

			if (m_state->getHeart1()->situation == 2)
				m_state->zero_heart = true;

			m_state->getPlayer()->m_pos_x = -12.0f;
			m_state->getPlayer()->m_pos_y = 9.0f;

			m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_pos_x;
			m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_pos_y;

			graphics::playSound(m_state->getFullAssetPath("Losing sound effect.wav"), 1.0f);   //sound

			m_state->getPlayer()->m_vx = 0.0f;
			if (m_state->player_has_key || m_state->player_has_map) {
				m_state->getPlayer()->teleport(-12.0f, 3.0f);
			}
			else {
				m_state->getPlayer()->teleport(-12.0f, 9.0f);
			}

			m_arrows.erase(it); // Διαγράφει το στοιχείο από το διάνυσμα
			break;
		}
	}


}

void Arrow::moveArrows(float dt)
{

	float delta_time = dt / 1000.0f;

	// Stage 2 code: Acceleration-based velocity


	auto it = m_arrows.begin();
	while (it != m_arrows.end()) {
		it->m_pos_x += m_evx * delta_time * move;
		if (it->m_pos_x <= leftlim) {
			it = m_arrows.erase(it); // Διαγράφει το στοιχείο και μετακινεί το iterator στο επόμενο στοιχείο
		}
		else {
			++it; // Μετακινεί το iterator στο επόμενο στοιχείο
		}
	}

}

void Arrow::update(float dt)
{
	// Αυξάνει τον χρόνο που έχει περάσει από την τελευταία δημιουργία τόξου
	m_arrowCreationTimer += dt / 1000.0f; // Ο χρόνος dt είναι σε χιλιοδευτερόλεπτα, οπότε το μετατρέπουμε σε δευτερόλεπτα

	// Έλεγχος αν έχουν περάσει τα 5 δευτερόλεπτα
	if (m_arrowCreationTimer >= m_arrowCreationInterval) {
		// Δημιουργία νέου τόξου
		m_arrows.push_back(Box(pos_x, pos_y, 0, 0));
		m_arrow_names.push_back("Arrow.png");

		

		// Επαναφορά του χρονόμετρου
		m_arrowCreationTimer = 0.0f;
	}

	checkCollisionsWithArrows();
	moveArrows(dt);
	GameObject::update(dt);
}

void Arrow::draw()
{
	int i = 0;
	for (auto& arrow : m_arrows)
	{


		Box& box = arrow;
		std::string& name = m_arrow_names[i];

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		m_arrows_brush.texture = m_state->getFullAssetPath(name);

		graphics::drawRect(x, y, m_arrows_size, m_arrows_size, m_arrows_brush);

		if (m_state->m_debugging)
			graphics::drawRect(x, y, m_arrows_size, m_arrows_size, m_arrows_brush_debug);

		i++;
	}
}

void Arrow::init()
{

		m_arrows.push_back(Box(pos_x, pos_y, 0, 0));
		m_arrow_names.push_back("Arrow.png");
	
	

	m_arrows_brush.outline_opacity = 0.0f;
	m_arrows_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_arrows_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_arrows_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);
}
