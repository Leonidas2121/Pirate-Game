#include "block.h"
#include "player.h"
#include "util.h"






void Block::checkCollisionsWithBlocks()
{
	/*
	for (auto& box : m_blocks)
	{
		if (m_state->getPlayer()->intersect(box))
			printf("*");
	}
	*/



	for (auto& block : m_blocks)
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectDown(block))
		{


			m_state->getPlayer()->m_pos_y += offset;

			// add sound event
			if (m_state->getPlayer()->m_vy > 1.0f)
				graphics::playSound(m_state->getFullAssetPath("human-impact-on-ground-6982.wav"), 0.03f);

			m_state->flag = true;

			m_state->flag2 = true;




			m_state->getPlayer()->m_vy = 0.0f;

			break;
		}

	}

	for (auto& block : m_blocks)
	{
		float offset = 0.0f;

		if (offset = m_state->getPlayer()->intersectSideways(block))
		{

			m_state->getPlayer()->m_pos_x += offset;

			m_state->getPlayer()->m_vx = 0.0f;

			m_state->getPlayer()->m_vy = 0.02f;

			m_state->flag2 = false;

			break;
		}

	}



	for (auto& block : m_blocks)
	{
		float offset = 0.0f;
		Player* player2 = m_state->getPlayer();
		Player player = *player2;
		if (offset = block.intersectDown(player))
		{


			m_state->getPlayer()->m_pos_y -= offset;

			// add sound event
			if (m_state->getPlayer()->m_vy > 1.0f)
				graphics::playSound(m_state->getFullAssetPath("human-impact-on-ground-6982.wav"), 0.15f);



			m_state->getPlayer()->m_vy = 0.0f;

			break;
		}
	}
}

void Block::checkDeletes()
{
	// Ορίζουμε έναν διακόπτη για τη διαγραφή
	static bool canDelete = true;

	// Έλεγχος αν το Q πατιέται
	if (m_state->statment < 3) {
		if (graphics::getKeyState(graphics::SCANCODE_Q) && (m_state->getPlayer()->m_pos_x <= -14.23f && m_state->getPlayer()->m_pos_y <= 2.1f)) {
			if (canDelete) {
				// Διαγραφή του πρώτου στοιχείου
				m_blocks.erase(m_blocks.begin());
				graphics::playSound(m_state->getFullAssetPath("stones-falling-6375.wav"), 0.2f);
				canDelete = false; // Απενεργοποίηση του διακόπτη
				m_state->statment++;
			}
		}
		else {
			// Αν το Q δεν πατιέται, επαναφέρουμε τον διακόπτη
			canDelete = true;
		}
	
	}
	else if (m_state->statment < 6 && m_state->player_has_map) {
		if (graphics::getKeyState(graphics::SCANCODE_Q) && (m_state->getPlayer()->m_pos_x >= 29.2f && m_state->getPlayer()->m_pos_y <= 8.15f && m_state->getPlayer()->m_pos_y >= 6.0f)) {
			if (canDelete) {
				// Διαγραφή του πρώτου στοιχείου
				m_blocks.erase(m_blocks.begin());
				graphics::playSound(m_state->getFullAssetPath("stones-falling-6375.wav"), 0.2f);
				canDelete = false; // Απενεργοποίηση του διακόπτη
				m_state->statment++;
			}
		}
		else {
			// Αν το Q δεν πατιέται, επαναφέρουμε τον διακόπτη
			canDelete = true;
		}
	}


}

void Block::update(float dt)
{
	checkCollisionsWithBlocks();
	checkDeletes();
	GameObject::update(dt);
}


void Block::draw()
{
	std::string& name = m_block_names[0];
	m_block_brush.texture = m_state->getFullAssetPath(name);
	for (auto& box : m_blocks)
	{

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		

		graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush);

		if (m_state->m_debugging)
			graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush_debug);
	}

	

}






void Block::init()
{
	m_blocks.push_back(Box(-15, 3, 1, 1));
	m_blocks.push_back(Box(-16, 3, 1, 1));
	m_blocks.push_back(Box(-17, 3, 1, 1));

	m_blocks.push_back(Box(30, 9, 1, 1));
	m_blocks.push_back(Box(31, 9, 1, 1));
	m_blocks.push_back(Box(32, 9, 1, 1));

	m_blocks.push_back(Box(33, 10, 1, 1));
	m_blocks.push_back(Box(34, 10, 1, 1));
	m_blocks.push_back(Box(35, 10, 1, 1));
	m_blocks.push_back(Box(33, 9, 1, 1));
	m_blocks.push_back(Box(34, 9, 1, 1));
	m_blocks.push_back(Box(35, 9, 1, 1));
	m_blocks.push_back(Box(33, 8, 1, 1));
	m_blocks.push_back(Box(34, 8, 1, 1));
	m_blocks.push_back(Box(35, 8, 1, 1));
	m_blocks.push_back(Box(33, 7, 1, 1));
	m_blocks.push_back(Box(34, 7, 1, 1));
	m_blocks.push_back(Box(35, 7, 1, 1));
	m_blocks.push_back(Box(33, 6, 1, 1));
	m_blocks.push_back(Box(34, 6, 1, 1));
	m_blocks.push_back(Box(35, 6, 1, 1));
	m_blocks.push_back(Box(33, 5, 1, 1));
	m_blocks.push_back(Box(34, 5, 1, 1));
	m_blocks.push_back(Box(35, 5, 1, 1));
	m_blocks.push_back(Box(33, 4, 1, 1));
	m_blocks.push_back(Box(34, 4, 1, 1));
	m_blocks.push_back(Box(35, 4, 1, 1));


	m_blocks.push_back(Box(-18, 3, 1, 1));
	m_blocks.push_back(Box(-18, 2, 1, 1));
	m_blocks.push_back(Box(-18, 1, 1, 1));
	m_blocks.push_back(Box(-18, 0, 1, 1));
	m_blocks.push_back(Box(-18, -1, 1, 1));
	m_blocks.push_back(Box(-18, -2, 1, 1));
	m_blocks.push_back(Box(-18, 4, 1, 1));

	m_blocks.push_back(Box(-19, 3, 1, 1));
	m_blocks.push_back(Box(-19, 2, 1, 1));
	m_blocks.push_back(Box(-19, 1, 1, 1));
	m_blocks.push_back(Box(-19, 0, 1, 1));
	m_blocks.push_back(Box(-19, -1, 1, 1));
	m_blocks.push_back(Box(-19, -2, 1, 1));
	m_blocks.push_back(Box(-19, 4, 1, 1));

	m_blocks.push_back(Box(-20, 3, 1, 1));
	m_blocks.push_back(Box(-20, 2, 1, 1));
	m_blocks.push_back(Box(-20, 1, 1, 1));
	m_blocks.push_back(Box(-20, 0, 1, 1));
	m_blocks.push_back(Box(-20, -1, 1, 1));
	m_blocks.push_back(Box(-20, -2, 1, 1));
	m_blocks.push_back(Box(-20, 4, 1, 1));

	m_blocks.push_back(Box(-15, 9, 1, 1));     //ARISTERI KOLONA
	m_blocks.push_back(Box(-15, 8, 1, 1));
	m_blocks.push_back(Box(-15, 7, 1, 1));
	m_blocks.push_back(Box(-15, 6, 1, 1));
	m_blocks.push_back(Box(-15, 5, 1, 1));
	m_blocks.push_back(Box(-15, 4, 1, 1));
	
	m_blocks.push_back(Box(-15, 2, 1, 1));
	m_blocks.push_back(Box(-15, 1, 1, 1));
	m_blocks.push_back(Box(-15, 0, 1, 1));

	m_blocks.push_back(Box(-15, -1, 1, 1));
	m_blocks.push_back(Box(-15, -2, 1, 1));
	m_blocks.push_back(Box(-15, -3, 1, 1));
	m_blocks.push_back(Box(-15, -4, 1, 1));
	//m_blocks.push_back(Box(-15, -5, 1, 1));
	//m_blocks.push_back(Box(-15, -6, 1, 1));
	//m_blocks.push_back(Box(-15, -7, 1, 1));
	//m_blocks.push_back(Box(-15, -8, 1, 1));
	//m_blocks.push_back(Box(-15, -9, 1, 1));



	m_blocks.push_back(Box(-14, 7, 1, 1));    //PATOMA
	m_blocks.push_back(Box(-13, 7, 1, 1));
	m_blocks.push_back(Box(-12, 7, 1, 1));
	m_blocks.push_back(Box(-11, 7, 1, 1));
	m_blocks.push_back(Box(-10, 7, 1, 1));
	m_blocks.push_back(Box(-9, 7, 1, 1));
	m_blocks.push_back(Box(-8, 7, 1, 1));
	m_blocks.push_back(Box(-7, 7, 1, 1));
	m_blocks.push_back(Box(-6, 7, 1, 1));
	m_blocks.push_back(Box(-5, 7, 1, 1));

	m_blocks.push_back(Box(-14, 6, 1, 1));
	m_blocks.push_back(Box(-13, 6, 1, 1));
	m_blocks.push_back(Box(-12, 6, 1, 1));
	m_blocks.push_back(Box(-11, 6, 1, 1));
	m_blocks.push_back(Box(-10, 6, 1, 1));
	m_blocks.push_back(Box(-9, 6, 1, 1));
	m_blocks.push_back(Box(-8, 6, 1, 1));
	m_blocks.push_back(Box(-7, 6, 1, 1));
	m_blocks.push_back(Box(-6, 6, 1, 1));
	m_blocks.push_back(Box(-5, 6, 1, 1));

	m_blocks.push_back(Box(-14, 5, 1, 1));
	m_blocks.push_back(Box(-13, 5, 1, 1));
	m_blocks.push_back(Box(-12, 5, 1, 1));
	m_blocks.push_back(Box(-11, 5, 1, 1));
	m_blocks.push_back(Box(-10, 5, 1, 1));
	m_blocks.push_back(Box(-9, 5, 1, 1));
	m_blocks.push_back(Box(-8, 5, 1, 1));
	m_blocks.push_back(Box(-7, 5, 1, 1));
	m_blocks.push_back(Box(-6, 5, 1, 1));
	m_blocks.push_back(Box(-5, 5, 1, 1));

	m_blocks.push_back(Box(-14, 4, 1, 1));
	m_blocks.push_back(Box(-13, 4, 1, 1));
	m_blocks.push_back(Box(-12, 4, 1, 1));
	m_blocks.push_back(Box(-11, 4, 1, 1));
	m_blocks.push_back(Box(-10, 4, 1, 1));
	m_blocks.push_back(Box(-9, 4, 1, 1));
	m_blocks.push_back(Box(-8, 4, 1, 1));
	m_blocks.push_back(Box(-7, 4, 1, 1));
	m_blocks.push_back(Box(-6, 4, 1, 1));
	m_blocks.push_back(Box(-5, 4, 1, 1));

	m_blocks.push_back(Box(-15, 10, 1, 1));
	m_blocks.push_back(Box(-14, 10, 1, 1));
	m_blocks.push_back(Box(-13, 10, 1, 1));
	m_blocks.push_back(Box(-12, 10, 1, 1));
	m_blocks.push_back(Box(-11, 10, 1, 1));
	m_blocks.push_back(Box(-10, 10, 1, 1));




	m_blocks.push_back(Box(-7, 10, 1, 1));
	m_blocks.push_back(Box(-6, 10, 1, 1));
	m_blocks.push_back(Box(-5, 10, 1, 1));
	m_blocks.push_back(Box(-4, 10, 1, 1));



	m_blocks.push_back(Box(12, 10, 1, 1));
	m_blocks.push_back(Box(13, 10, 1, 1));
	m_blocks.push_back(Box(14, 10, 1, 1));
	m_blocks.push_back(Box(14, 11, 1, 1));
	m_blocks.push_back(Box(14, 12, 1, 1));
	m_blocks.push_back(Box(15, 11, 1, 1));
	m_blocks.push_back(Box(15, 12, 1, 1));
	m_blocks.push_back(Box(15, 10, 1, 1));
	m_blocks.push_back(Box(16, 11, 1, 1));
	m_blocks.push_back(Box(16, 12, 1, 1));
	m_blocks.push_back(Box(16, 10, 1, 1));
	m_blocks.push_back(Box(17, 10, 1, 1));
	m_blocks.push_back(Box(17, 12, 1, 1));
	m_blocks.push_back(Box(18, 10, 1, 1));
	m_blocks.push_back(Box(18, 12, 1, 1));
	m_blocks.push_back(Box(19, 10, 1, 1));
	m_blocks.push_back(Box(19, 12, 1, 1));
	m_blocks.push_back(Box(20, 12, 1, 1));
	m_blocks.push_back(Box(21, 12, 1, 1));
	m_blocks.push_back(Box(22, 10, 1, 1));
	m_blocks.push_back(Box(22, 11, 1, 1));
	m_blocks.push_back(Box(22, 12, 1, 1));
	m_blocks.push_back(Box(23, 10, 1, 1));
	m_blocks.push_back(Box(23, 11, 1, 1));
	m_blocks.push_back(Box(23, 12, 1, 1));
	m_blocks.push_back(Box(24, 10, 1, 1));
	m_blocks.push_back(Box(24, 11, 1, 1));
	m_blocks.push_back(Box(24, 12, 1, 1));
	m_blocks.push_back(Box(25, 10, 1, 1));           //apo edo
	m_blocks.push_back(Box(25, 11, 1, 1));
	m_blocks.push_back(Box(25, 12, 1, 1));
	m_blocks.push_back(Box(26, 10, 1, 1));
	m_blocks.push_back(Box(26, 11, 1, 1));
	m_blocks.push_back(Box(26, 12, 1, 1));
	m_blocks.push_back(Box(27, 10, 1, 1));
	m_blocks.push_back(Box(27, 11, 1, 1));
	m_blocks.push_back(Box(27, 12, 1, 1));
	m_blocks.push_back(Box(28, 10, 1, 1));
	m_blocks.push_back(Box(28, 11, 1, 1));
	m_blocks.push_back(Box(28, 12, 1, 1));
	m_blocks.push_back(Box(29, 10, 1, 1));
	m_blocks.push_back(Box(29, 11, 1, 1));
	m_blocks.push_back(Box(29, 12, 1, 1));
	m_blocks.push_back(Box(30, 10, 1, 1));
	m_blocks.push_back(Box(30, 11, 1, 1));
	m_blocks.push_back(Box(30, 12, 1, 1));

	
	m_blocks.push_back(Box(30, 8, 1, 1));
	m_blocks.push_back(Box(30, 7, 1, 1));
	m_blocks.push_back(Box(30, 6, 1, 1));
	m_blocks.push_back(Box(30, 5, 1, 1));
	m_blocks.push_back(Box(30, 4, 1, 1));
	m_blocks.push_back(Box(31, 3, 1, 1));
	m_blocks.push_back(Box(31, 2, 1, 1));
	m_blocks.push_back(Box(31, 1, 1, 1));
	m_blocks.push_back(Box(30, -0, 1, 1));
	m_blocks.push_back(Box(31, 0, 1, 1));
	m_blocks.push_back(Box(31, 4, 1, 1));
	//m_blocks.push_back(Box(30, -7, 1, 1));
	//m_blocks.push_back(Box(30, -6, 1, 1));
	//m_blocks.push_back(Box(30, -5, 1, 1));
	m_blocks.push_back(Box(30, -4, 1, 1));
	m_blocks.push_back(Box(30, -3, 1, 1));
	m_blocks.push_back(Box(30, -2, 1, 1));
	m_blocks.push_back(Box(30, -1, 1, 1));

	m_blocks.push_back(Box(30, -1, 1, 1));    //TAVANI
	m_blocks.push_back(Box(29, -1, 1, 1));
	m_blocks.push_back(Box(28, -1, 1, 1));
	m_blocks.push_back(Box(27, -1, 1, 1));
	m_blocks.push_back(Box(26, -1, 1, 1));
	m_blocks.push_back(Box(25, -1, 1, 1));
	m_blocks.push_back(Box(24, -1, 1, 1));
	m_blocks.push_back(Box(23, -1, 1, 1));
	m_blocks.push_back(Box(22, -1, 1, 1));
	m_blocks.push_back(Box(21, -1, 1, 1));
	m_blocks.push_back(Box(20, -1, 1, 1));
	m_blocks.push_back(Box(19, -1, 1, 1));
	m_blocks.push_back(Box(18, -1, 1, 1));
	m_blocks.push_back(Box(17, -1, 1, 1));
	m_blocks.push_back(Box(16, -1, 1, 1));
	m_blocks.push_back(Box(15, -1, 1, 1));
	m_blocks.push_back(Box(14, -1, 1, 1));
	m_blocks.push_back(Box(13, -1, 1, 1));
	m_blocks.push_back(Box(12, -1, 1, 1));
	m_blocks.push_back(Box(11, -1, 1, 1));
	m_blocks.push_back(Box(10, -1, 1, 1));
	m_blocks.push_back(Box(9, -1, 1, 1));
	m_blocks.push_back(Box(8, -1, 1, 1));
	m_blocks.push_back(Box(7, -1, 1, 1));
	m_blocks.push_back(Box(6, -1, 1, 1));
	m_blocks.push_back(Box(5, -1, 1, 1));
	m_blocks.push_back(Box(4, -1, 1, 1));
	m_blocks.push_back(Box(3, -1, 1, 1));
	m_blocks.push_back(Box(2, -1, 1, 1));
	m_blocks.push_back(Box(1, -1, 1, 1));

	m_blocks.push_back(Box(0, -1, 1, 1));




	m_blocks.push_back(Box(-15, -1, 1, 1));
	m_blocks.push_back(Box(-14, -1, 1, 1));
	m_blocks.push_back(Box(-13, -1, 1, 1));
	m_blocks.push_back(Box(-12, -1, 1, 1));
	m_blocks.push_back(Box(-11, -1, 1, 1));

	m_blocks.push_back(Box(-10, -1, 1, 1));
	m_blocks.push_back(Box(-9, -1, 1, 1));
	m_blocks.push_back(Box(-8, -1, 1, 1));
	m_blocks.push_back(Box(-7, -1, 1, 1));
	m_blocks.push_back(Box(-6, -1, 1, 1));
	m_blocks.push_back(Box(-5, -1, 1, 1));
	m_blocks.push_back(Box(-4, -1, 1, 1));
	m_blocks.push_back(Box(-3, -1, 1, 1));
	m_blocks.push_back(Box(-2, -1, 1, 1));
	m_blocks.push_back(Box(-1, -1, 1, 1));
	m_blocks.push_back(Box(30, 0, 1, 1));
	m_blocks.push_back(Box(29, 0, 1, 1));
	m_blocks.push_back(Box(28, 0, 1, 1));
	m_blocks.push_back(Box(27, 0, 1, 1));
	m_blocks.push_back(Box(26, 0, 1, 1));
	m_blocks.push_back(Box(25, 0, 1, 1));
	m_blocks.push_back(Box(24, 0, 1, 1));
	m_blocks.push_back(Box(23, 0, 1, 1));
	m_blocks.push_back(Box(22, 0, 1, 1));
	m_blocks.push_back(Box(21, 0, 1, 1));

	m_blocks.push_back(Box(20, 0, 1, 1));
	m_blocks.push_back(Box(19, 0, 1, 1));
	m_blocks.push_back(Box(18, 0, 1, 1));
	m_blocks.push_back(Box(17, 0, 1, 1));
	m_blocks.push_back(Box(16, 0, 1, 1));
	m_blocks.push_back(Box(15, 0, 1, 1));
	m_blocks.push_back(Box(14, 0, 1, 1));
	m_blocks.push_back(Box(13, 0, 1, 1));
	m_blocks.push_back(Box(12, 0, 1, 1));
	m_blocks.push_back(Box(11, 0, 1, 1));

	m_blocks.push_back(Box(10, 0, 1, 1));
	m_blocks.push_back(Box(9, 0, 1, 1));
	m_blocks.push_back(Box(8, 0, 1, 1));
	m_blocks.push_back(Box(7, 0, 1, 1));
	m_blocks.push_back(Box(6, 0, 1, 1));
	m_blocks.push_back(Box(5, 0, 1, 1));
	m_blocks.push_back(Box(4, 0, 1, 1));
	m_blocks.push_back(Box(3, 0, 1, 1));
	m_blocks.push_back(Box(2, 0, 1, 1));
	m_blocks.push_back(Box(1, 0, 1, 1));

	m_blocks.push_back(Box(0, 0, 1, 1));
	m_blocks.push_back(Box(-15, 0, 1, 1));
	m_blocks.push_back(Box(-14, 0, 1, 1));
	m_blocks.push_back(Box(-13, 0, 1, 1));
	m_blocks.push_back(Box(-12, 0, 1, 1));
	m_blocks.push_back(Box(-11, 0, 1, 1));

	m_blocks.push_back(Box(-10, 0, 1, 1));
	m_blocks.push_back(Box(-9, 0, 1, 1));
	m_blocks.push_back(Box(-8, 0, 1, 1));
	m_blocks.push_back(Box(-7, 0, 1, 1));
	m_blocks.push_back(Box(-6, 0, 1, 1));
	m_blocks.push_back(Box(-5, 0, 1, 1));
	m_blocks.push_back(Box(-4, 0, 1, 1));
	m_blocks.push_back(Box(-3, 0, 1, 1));
	m_blocks.push_back(Box(-2, 0, 1, 1));
	m_blocks.push_back(Box(-1, 0, 1, 1));

	m_blocks.push_back(Box(30, -2, 1, 1));
	m_blocks.push_back(Box(29, -2, 1, 1));
	m_blocks.push_back(Box(28, -2, 1, 1));
	m_blocks.push_back(Box(27, -2, 1, 1));
	m_blocks.push_back(Box(26, -2, 1, 1));
	m_blocks.push_back(Box(25, -2, 1, 1));
	m_blocks.push_back(Box(24, -2, 1, 1));
	m_blocks.push_back(Box(23, -2, 1, 1));
	m_blocks.push_back(Box(22, -2, 1, 1));
	m_blocks.push_back(Box(21, -2, 1, 1));

	m_blocks.push_back(Box(20, -2, 1, 1));
	m_blocks.push_back(Box(19, -2, 1, 1));
	m_blocks.push_back(Box(18, -2, 1, 1));
	m_blocks.push_back(Box(17, -2, 1, 1));
	m_blocks.push_back(Box(16, -2, 1, 1));
	m_blocks.push_back(Box(15, -2, 1, 1));
	m_blocks.push_back(Box(14, -2, 1, 1));
	m_blocks.push_back(Box(13, -2, 1, 1));
	m_blocks.push_back(Box(12, -2, 1, 1));
	m_blocks.push_back(Box(11, -2, 1, 1));

	m_blocks.push_back(Box(10, -2, 1, 1));
	m_blocks.push_back(Box(9, -2, 1, 1));
	m_blocks.push_back(Box(8, -2, 1, 1));
	m_blocks.push_back(Box(7, -2, 1, 1));
	m_blocks.push_back(Box(6, -2, 1, 1));
	m_blocks.push_back(Box(5, -2, 1, 1));
	m_blocks.push_back(Box(4, -2, 1, 1));
	m_blocks.push_back(Box(3, -2, 1, 1));
	m_blocks.push_back(Box(2, -2, 1, 1));
	m_blocks.push_back(Box(1, -2, 1, 1));

	m_blocks.push_back(Box(0, -2, 1, 1));
	m_blocks.push_back(Box(-15, -2, 1, 1));
	m_blocks.push_back(Box(-14, -2, 1, 1));
	m_blocks.push_back(Box(-13, -2, 1, 1));
	m_blocks.push_back(Box(-12, -2, 1, 1));
	m_blocks.push_back(Box(-11, -2, 1, 1));

	m_blocks.push_back(Box(-10, -2, 1, 1));
	m_blocks.push_back(Box(-9, -2, 1, 1));
	m_blocks.push_back(Box(-8, -2, 1, 1));
	m_blocks.push_back(Box(-7, -2, 1, 1));
	m_blocks.push_back(Box(-6, -2, 1, 1));
	m_blocks.push_back(Box(-5, -2, 1, 1));
	m_blocks.push_back(Box(-4, -2, 1, 1));
	m_blocks.push_back(Box(-3, -2, 1, 1));
	m_blocks.push_back(Box(-2, -2, 1, 1));
	m_blocks.push_back(Box(-1, -2, 1, 1));

	m_blocks.push_back(Box(30, -3, 1, 1));
	m_blocks.push_back(Box(29, -3, 1, 1));
	m_blocks.push_back(Box(28, -3, 1, 1));
	m_blocks.push_back(Box(27, -3, 1, 1));
	m_blocks.push_back(Box(26, -3, 1, 1));
	m_blocks.push_back(Box(25, -3, 1, 1));
	m_blocks.push_back(Box(24, -3, 1, 1));
	m_blocks.push_back(Box(23, -3, 1, 1));
	m_blocks.push_back(Box(22, -3, 1, 1));
	m_blocks.push_back(Box(21, -3, 1, 1));

	m_blocks.push_back(Box(20, -3, 1, 1));
	m_blocks.push_back(Box(19, -3, 1, 1));
	m_blocks.push_back(Box(18, -3, 1, 1));
	m_blocks.push_back(Box(17, -3, 1, 1));
	m_blocks.push_back(Box(16, -3, 1, 1));
	m_blocks.push_back(Box(15, -3, 1, 1));
	m_blocks.push_back(Box(14, -3, 1, 1));
	m_blocks.push_back(Box(13, -3, 1, 1));
	m_blocks.push_back(Box(12, -3, 1, 1));
	m_blocks.push_back(Box(11, -3, 1, 1));

	m_blocks.push_back(Box(10, -3, 1, 1));
	m_blocks.push_back(Box(9, -3, 1, 1));
	m_blocks.push_back(Box(8, -3, 1, 1));
	m_blocks.push_back(Box(7, -3, 1, 1));
	m_blocks.push_back(Box(6, -3, 1, 1));
	m_blocks.push_back(Box(5, -3, 1, 1));
	m_blocks.push_back(Box(4, -3, 1, 1));
	m_blocks.push_back(Box(3, -3, 1, 1));
	m_blocks.push_back(Box(2, -3, 1, 1));
	m_blocks.push_back(Box(1, -3, 1, 1));

	m_blocks.push_back(Box(0, -3, 1, 1));
	m_blocks.push_back(Box(-15, -3, 1, 1));
	m_blocks.push_back(Box(-14, -3, 1, 1));
	m_blocks.push_back(Box(-13, -3, 1, 1));
	m_blocks.push_back(Box(-12, -3, 1, 1));
	m_blocks.push_back(Box(-11, -3, 1, 1));

	m_blocks.push_back(Box(-10, -3, 1, 1));
	m_blocks.push_back(Box(-9, -3, 1, 1));
	m_blocks.push_back(Box(-8, -3, 1, 1));
	m_blocks.push_back(Box(-7, -3, 1, 1));
	m_blocks.push_back(Box(-6, -3, 1, 1));
	m_blocks.push_back(Box(-5, -3, 1, 1));
	m_blocks.push_back(Box(-4, -3, 1, 1));
	m_blocks.push_back(Box(-3, -3, 1, 1));
	m_blocks.push_back(Box(-2, -3, 1, 1));
	m_blocks.push_back(Box(-1, -3, 1, 1));

	m_blocks.push_back(Box(30, -4, 1, 1));
	m_blocks.push_back(Box(29, -4, 1, 1));
	m_blocks.push_back(Box(28, -4, 1, 1));
	m_blocks.push_back(Box(27, -4, 1, 1));
	m_blocks.push_back(Box(26, -4, 1, 1));
	m_blocks.push_back(Box(25, -4, 1, 1));
	m_blocks.push_back(Box(24, -4, 1, 1));
	m_blocks.push_back(Box(23, -4, 1, 1));
	m_blocks.push_back(Box(22, -4, 1, 1));
	m_blocks.push_back(Box(21, -4, 1, 1));

	m_blocks.push_back(Box(20, -4, 1, 1));
	m_blocks.push_back(Box(19, -4, 1, 1));
	m_blocks.push_back(Box(18, -4, 1, 1));
	m_blocks.push_back(Box(17, -4, 1, 1));
	m_blocks.push_back(Box(16, -4, 1, 1));
	m_blocks.push_back(Box(15, -4, 1, 1));
	m_blocks.push_back(Box(14, -4, 1, 1));
	m_blocks.push_back(Box(13, -4, 1, 1));
	m_blocks.push_back(Box(12, -4, 1, 1));
	m_blocks.push_back(Box(11, -4, 1, 1));

	m_blocks.push_back(Box(10, -4, 1, 1));
	m_blocks.push_back(Box(9, -4, 1, 1));
	m_blocks.push_back(Box(8, -4, 1, 1));
	m_blocks.push_back(Box(7, -4, 1, 1));
	m_blocks.push_back(Box(6, -4, 1, 1));
	m_blocks.push_back(Box(5, -4, 1, 1));
	m_blocks.push_back(Box(4, -4, 1, 1));
	m_blocks.push_back(Box(3, -4, 1, 1));
	m_blocks.push_back(Box(2, -4, 1, 1));
	m_blocks.push_back(Box(1, -4, 1, 1));

	m_blocks.push_back(Box(0, -4, 1, 1));
	m_blocks.push_back(Box(-15, -4, 1, 1));
	m_blocks.push_back(Box(-14, -4, 1, 1));
	m_blocks.push_back(Box(-13, -4, 1, 1));
	m_blocks.push_back(Box(-12, -4, 1, 1));
	m_blocks.push_back(Box(-11, -4, 1, 1));

	m_blocks.push_back(Box(-10, -4, 1, 1));
	m_blocks.push_back(Box(-9, -4, 1, 1));
	m_blocks.push_back(Box(-8, -4, 1, 1));
	m_blocks.push_back(Box(-7, -4, 1, 1));
	m_blocks.push_back(Box(-6, -4, 1, 1));
	m_blocks.push_back(Box(-5, -4, 1, 1));
	m_blocks.push_back(Box(-4, -4, 1, 1));
	m_blocks.push_back(Box(-3, -4, 1, 1));
	m_blocks.push_back(Box(-2, -4, 1, 1));
	m_blocks.push_back(Box(-1, -4, 1, 1));

	//mesaio

	m_blocks.push_back(Box(-4, 7, 1, 1));
	m_blocks.push_back(Box(-4, 6, 1, 1));
	m_blocks.push_back(Box(-4, 5, 1, 1));
	m_blocks.push_back(Box(-4, 4, 1, 1));
	//m_blocks.push_back(Box(-4, 3, 1, 1));


	//m_blocks.push_back(Box(-3, 7, 1, 1));
	//m_blocks.push_back(Box(-3, 6, 1, 1));
	m_blocks.push_back(Box(-3, 5, 1, 1));
	m_blocks.push_back(Box(-3, 4, 1, 1));
	//m_blocks.push_back(Box(-3, 3, 1, 1));


	//m_blocks.push_back(Box(-2, 7, 1, 1));
	//m_blocks.push_back(Box(-2, 6, 1, 1));
	m_blocks.push_back(Box(-2, 5, 1, 1));
	m_blocks.push_back(Box(-2, 4, 1, 1));
	//m_blocks.push_back(Box(-2, 3, 1, 1));

	//m_blocks.push_back(Box(-1, 7, 1, 1));
	//m_blocks.push_back(Box(-1, 6, 1, 1));
	m_blocks.push_back(Box(-1, 5, 1, 1));
	m_blocks.push_back(Box(-1, 4, 1, 1));
	//m_blocks.push_back(Box(-1, 3, 1, 1));


	//m_blocks.push_back(Box(0, 7, 1, 1));
	//m_blocks.push_back(Box(0, 6, 1, 1));
	m_blocks.push_back(Box(0, 5, 1, 1));
	m_blocks.push_back(Box(0, 4, 1, 1));
	//m_blocks.push_back(Box(0, 3, 1, 1));


	//m_blocks.push_back(Box(1, 7, 1, 1));
	//m_blocks.push_back(Box(1, 6, 1, 1));
	m_blocks.push_back(Box(1, 5, 1, 1));
	m_blocks.push_back(Box(1, 4, 1, 1));
	//m_blocks.push_back(Box(1, 3, 1, 1));

	//m_blocks.push_back(Box(2, 7, 1, 1));
	//m_blocks.push_back(Box(2, 6, 1, 1));
	m_blocks.push_back(Box(2, 5, 1, 1));
	m_blocks.push_back(Box(2, 4, 1, 1));
	//m_blocks.push_back(Box(2, 3, 1, 1));


	//m_blocks.push_back(Box(3, 7, 1, 1));
	//m_blocks.push_back(Box(3, 6, 1, 1));
	m_blocks.push_back(Box(3, 5, 1, 1));
	m_blocks.push_back(Box(3, 4, 1, 1));
	//m_blocks.push_back(Box(3, 3, 1, 1));


	//m_blocks.push_back(Box(4, 7, 1, 1));
	//m_blocks.push_back(Box(4, 6, 1, 1));
	m_blocks.push_back(Box(4, 5, 1, 1));
	m_blocks.push_back(Box(4, 4, 1, 1));
	//m_blocks.push_back(Box(4, 3, 1, 1));

	//m_blocks.push_back(Box(5, 7, 1, 1));
	//m_blocks.push_back(Box(5, 6, 1, 1));
	m_blocks.push_back(Box(5, 5, 1, 1));
	m_blocks.push_back(Box(5, 4, 1, 1));
	//m_blocks.push_back(Box(5, 3, 1, 1));


	//m_blocks.push_back(Box(6, 7, 1, 1));
	//m_blocks.push_back(Box(6, 6, 1, 1));
	m_blocks.push_back(Box(6, 5, 1, 1));
	m_blocks.push_back(Box(6, 4, 1, 1));
	//m_blocks.push_back(Box(6, 3, 1, 1));


	//m_blocks.push_back(Box(7, 7, 1, 1));
	//m_blocks.push_back(Box(7, 6, 1, 1));
	m_blocks.push_back(Box(7, 5, 1, 1));
	m_blocks.push_back(Box(7, 4, 1, 1));
	//m_blocks.push_back(Box(7, 3, 1, 1));

	//m_blocks.push_back(Box(8, 7, 1, 1));
	//m_blocks.push_back(Box(8, 6, 1, 1));
	m_blocks.push_back(Box(8, 5, 1, 1));
	m_blocks.push_back(Box(8, 4, 1, 1));
	//m_blocks.push_back(Box(8, 3, 1, 1));


	//m_blocks.push_back(Box(9, 7, 1, 1));
	//m_blocks.push_back(Box(9, 6, 1, 1));
	m_blocks.push_back(Box(9, 5, 1, 1));
	m_blocks.push_back(Box(9, 4, 1, 1));
	//m_blocks.push_back(Box(9, 3, 1, 1));


	//m_blocks.push_back(Box(10, 7, 1, 1));
	//m_blocks.push_back(Box(10, 6, 1, 1));
	m_blocks.push_back(Box(10, 5, 1, 1));
	m_blocks.push_back(Box(10, 4, 1, 1));
	//m_blocks.push_back(Box(10, 3, 1, 1));

	//m_blocks.push_back(Box(11, 7, 1, 1));
	//m_blocks.push_back(Box(11, 6, 1, 1));
	m_blocks.push_back(Box(11, 5, 1, 1));
	m_blocks.push_back(Box(11, 4, 1, 1));
	//m_blocks.push_back(Box(11, 3, 1, 1));


	//m_blocks.push_back(Box(12, 7, 1, 1));
	//m_blocks.push_back(Box(12, 6, 1, 1));
	m_blocks.push_back(Box(12, 5, 1, 1));
	m_blocks.push_back(Box(12, 4, 1, 1));
	//m_blocks.push_back(Box(12, 3, 1, 1));


	m_blocks.push_back(Box(13, 7, 1, 1));
	m_blocks.push_back(Box(13, 6, 1, 1));
	m_blocks.push_back(Box(13, 5, 1, 1));
	m_blocks.push_back(Box(13, 4, 1, 1));
	//m_blocks.push_back(Box(13, 3, 1, 1));

	m_blocks.push_back(Box(14, 7, 1, 1));
	m_blocks.push_back(Box(14, 6, 1, 1));
	m_blocks.push_back(Box(14, 5, 1, 1));
	m_blocks.push_back(Box(14, 4, 1, 1));
	//m_blocks.push_back(Box(14, 3, 1, 1));

	m_blocks.push_back(Box(15, 7, 1, 1));
	m_blocks.push_back(Box(15, 6, 1, 1));
	m_blocks.push_back(Box(15, 5, 1, 1));
	m_blocks.push_back(Box(15, 4, 1, 1));
	//m_blocks.push_back(Box(15, 3, 1, 1));

	m_blocks.push_back(Box(16, 7, 1, 1));
	m_blocks.push_back(Box(16, 6, 1, 1));
	m_blocks.push_back(Box(16, 5, 1, 1));
	m_blocks.push_back(Box(16, 4, 1, 1));
	//m_blocks.push_back(Box(16, 3, 1, 1));

	m_blocks.push_back(Box(17, 7, 1, 1));
	m_blocks.push_back(Box(17, 6, 1, 1));
	m_blocks.push_back(Box(17, 5, 1, 1));
	m_blocks.push_back(Box(17, 4, 1, 1));
	//m_blocks.push_back(Box(17, 3, 1, 1));

	m_blocks.push_back(Box(18, 7, 1, 1));
	m_blocks.push_back(Box(18, 6, 1, 1));
	m_blocks.push_back(Box(18, 5, 1, 1));
	m_blocks.push_back(Box(18, 4, 1, 1));
	//m_blocks.push_back(Box(18, 3, 1, 1));

	m_blocks.push_back(Box(19, 7, 1, 1));
	m_blocks.push_back(Box(19, 6, 1, 1));
	m_blocks.push_back(Box(19, 5, 1, 1));
	m_blocks.push_back(Box(19, 4, 1, 1));
	//m_blocks.push_back(Box(19, 3, 1, 1));

	m_blocks.push_back(Box(20, 7, 1, 1));
	m_blocks.push_back(Box(20, 6, 1, 1));
	m_blocks.push_back(Box(20, 5, 1, 1));
	m_blocks.push_back(Box(20, 4, 1, 1));
	//m_blocks.push_back(Box(20, 3, 1, 1));

	m_blocks.push_back(Box(21, 7, 1, 1));
	m_blocks.push_back(Box(21, 6, 1, 1));
	m_blocks.push_back(Box(21, 5, 1, 1));
	m_blocks.push_back(Box(21, 4, 1, 1));
	//m_blocks.push_back(Box(21, 3, 1, 1));

	m_blocks.push_back(Box(22, 7, 1, 1));
	m_blocks.push_back(Box(22, 6, 1, 1));
	m_blocks.push_back(Box(22, 5, 1, 1));
	m_blocks.push_back(Box(22, 4, 1, 1));
	//m_blocks.push_back(Box(22, 3, 1, 1));

	m_blocks.push_back(Box(23, 7, 1, 1));
	m_blocks.push_back(Box(23, 6, 1, 1));
	m_blocks.push_back(Box(23, 5, 1, 1));
	m_blocks.push_back(Box(23, 4, 1, 1));
	//m_blocks.push_back(Box(23, 3, 1, 1));

	m_blocks.push_back(Box(24, 7, 1, 1));
	m_blocks.push_back(Box(24, 6, 1, 1));
	m_blocks.push_back(Box(24, 5, 1, 1));
	m_blocks.push_back(Box(24, 4, 1, 1));
	//m_blocks.push_back(Box(24, 3, 1, 1));

	m_blocks.push_back(Box(25, 7, 1, 1));
	m_blocks.push_back(Box(25, 6, 1, 1));
	m_blocks.push_back(Box(25, 5, 1, 1));
	m_blocks.push_back(Box(25, 4, 1, 1));
	//m_blocks.push_back(Box(25, 3, 1, 1));

	m_blocks.push_back(Box(28, 7, 1, 1));
	m_blocks.push_back(Box(28, 6, 1, 1));
	m_blocks.push_back(Box(28, 5, 1, 1));
	m_blocks.push_back(Box(28, 4, 1, 1));
	//m_blocks.push_back(Box(28, 3, 1, 1));

	m_blocks.push_back(Box(29, 7, 1, 1));
	m_blocks.push_back(Box(29, 6, 1, 1));
	m_blocks.push_back(Box(29, 5, 1, 1));
	m_blocks.push_back(Box(29, 4, 1, 1));
	//m_blocks.push_back(Box(29, 3, 1, 1));

	m_blocks.push_back(Box(30, 7, 1, 1));
	m_blocks.push_back(Box(30, 6, 1, 1));
	m_blocks.push_back(Box(30, 5, 1, 1));
	m_blocks.push_back(Box(30, 4, 1, 1));
	//m_blocks.push_back(Box(30, 3, 1, 1));

	m_blocks.push_back(Box(-13, 2, 1, 1));            //teleport sto mesaio
	m_blocks.push_back(Box(-12, 2, 1, 1));
	m_blocks.push_back(Box(-11, 2, 1, 1));

	m_blocks.push_back(Box(31, 10, 1, 1));
	
	m_blocks.push_back(Box(31, 8, 1, 1));
	m_blocks.push_back(Box(31, 7, 1, 1));
	m_blocks.push_back(Box(31, 6, 1, 1));
	m_blocks.push_back(Box(31, 5, 1, 1));
	m_blocks.push_back(Box(31, -1, 1, 1));
	m_blocks.push_back(Box(31, -2, 1, 1));

	m_blocks.push_back(Box(32, 10, 1, 1));
	
	m_blocks.push_back(Box(32, 8, 1, 1));
	m_blocks.push_back(Box(32, 7, 1, 1));
	m_blocks.push_back(Box(32, 6, 1, 1));
	m_blocks.push_back(Box(32, 5, 1, 1));
	m_blocks.push_back(Box(32, -1, 1, 1));
	m_blocks.push_back(Box(32, -2, 1, 1));
	m_blocks.push_back(Box(32, 4, 1, 1));
	m_blocks.push_back(Box(32, 3, 1, 1));
	m_blocks.push_back(Box(32, 2, 1, 1));
	m_blocks.push_back(Box(32, 1, 1, 1));
	m_blocks.push_back(Box(32, 0, 1, 1));

	m_blocks.push_back(Box(-16, 10, 1, 1));
	m_blocks.push_back(Box(-16, 9, 1, 1));
	m_blocks.push_back(Box(-16, 8, 1, 1));
	m_blocks.push_back(Box(-16, 7, 1, 1));
	m_blocks.push_back(Box(-16, 6, 1, 1));
	m_blocks.push_back(Box(-16, 5, 1, 1));
	m_blocks.push_back(Box(-16, -1, 1, 1));
	m_blocks.push_back(Box(-16, -2, 1, 1));
	m_blocks.push_back(Box(-16, 4, 1, 1));
	
	m_blocks.push_back(Box(-16, 2, 1, 1));
	m_blocks.push_back(Box(-16, 1, 1, 1));
	m_blocks.push_back(Box(-16, 0, 1, 1));

	m_blocks.push_back(Box(-17, 10, 1, 1));
	m_blocks.push_back(Box(-17, 9, 1, 1));
	m_blocks.push_back(Box(-17, 8, 1, 1));
	m_blocks.push_back(Box(-17, 7, 1, 1));
	m_blocks.push_back(Box(-17, 6, 1, 1));
	m_blocks.push_back(Box(-17, 5, 1, 1));
	m_blocks.push_back(Box(-17, -1, 1, 1));
	m_blocks.push_back(Box(-17, -2, 1, 1));
	m_blocks.push_back(Box(-17, 4, 1, 1));
	
	m_blocks.push_back(Box(-17, 2, 1, 1));
	m_blocks.push_back(Box(-17, 1, 1, 1));
	m_blocks.push_back(Box(-17, 0, 1, 1));

	m_blocks.push_back(Box(-17, -3, 1, 1));
	m_blocks.push_back(Box(-17, -4, 1, 1));
	m_blocks.push_back(Box(-16, -3, 1, 1));
	m_blocks.push_back(Box(-16, -4, 1, 1));

	m_blocks.push_back(Box(31, -3, 1, 1));
	m_blocks.push_back(Box(32, -3, 1, 1));


	m_block_names.push_back("sv766I86TZSF-RJ3cLu4nA-_1_.png");







	m_block_brush.outline_opacity = 0.0f;
	m_block_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_block_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_block_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);


}