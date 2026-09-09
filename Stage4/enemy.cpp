#include "enemy.h"
#include "player.h"
#include "util.h"

void Enemy::checkCollisionsWithEnemys()
{


	for (auto& enemy : m_enemys)
	{

		if (m_state->getPlayer()->intersect(enemy))
		{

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

			break;
		}
	}



}

void Enemy::moveEnemys(float dt)
{

	float delta_time = dt / 1000.0f;

	// Stage 2 code: Acceleration-based velocity


	for (auto& enemy : m_enemys)
	{

		if (enemy.m_pos_x <= leftlim) {

			enemy.m_pos_x = leftlim;
			m_evx = 1.0f;
		}
		else if (enemy.m_pos_x >= rightlim) {

			m_evx = 0.0f;
			enemy.m_pos_x = rightlim;
			m_evx = -1.0f;
		}
		enemy.m_pos_x += m_evx * delta_time * 2;
	}

	// friction
	//m_bx -= 0.2f * m_bx / (0.1f + fabs(m_bx));

	// apply static friction threshold
	//if (fabs(m_bx) < 0.01f)
	//m_bx = 0.0f;

	// adjust horizontal position
	//m_bricks.front().m_pos_x += m_bx * delta_time;
}

void Enemy::update(float dt)
{

	checkCollisionsWithEnemys();
	moveEnemys(dt);
	GameObject::update(dt);
}

void Enemy::draw()
{
	for (auto& enemy : m_enemys)
	{

		float x = enemy.m_pos_x + m_state->m_global_offset_x;
		float y = enemy.m_pos_y + m_state->m_global_offset_y;

		int sprite = (int)fmod(fabs(100.0f - x * 9.0f), m_enemy_names.size());

		m_enemys_brush.texture = m_enemy_names[sprite];


		if (m_evx == 1){
			graphics::setScale(1.0f, 1.0f);
		}else {
			graphics::setScale(-1.0f, 1.0f);
		}


		
		//graphics::setScale(1.0f, 1.0f);

		//graphics:graphics::setScale(-1.0f, 1.0f);
		graphics::drawRect(x, y, m_enemys_size * 0.75f, m_enemys_size * 0.75f, m_enemys_brush);
		graphics::resetPose();
	}

}

void Enemy::init()
{
	// stage 1
	m_enemys.push_back(Box(pos_x, pos_y, 0.5, 0.75));
	//m_enemys.push_back(Box(0, 3, 0.75, 0.75));
	//m_enemys.push_back(Box(8, 3, 0.75, 0.75));

	//m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_enemys.front().m_pos_x;
	//m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_enemys.front().m_pos_y;

	m_enemys_brush.fill_opacity = 1.0f;
	m_enemys_brush.outline_opacity = 0.0f;
	m_enemys_brush.texture = m_state->getFullAssetPath("Golem_03_Walking_000.png");

	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_000.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_001.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_002.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_003.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_004.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_005.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_006.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_007.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_008.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_009.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_010.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_011.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_012.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_013.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_014.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_015.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_016.png"));
	m_enemy_names.push_back(m_state->getFullAssetPath("Golem_03_Walking_017.png"));




	// Adjust width for finer collision detection
	m_width = 0.5f;
}
