#include "brick.h"
#include "player.h"
#include "util.h"

void Brick::checkCollisionsWithBricks()
{

		for (auto& brick : m_bricks)
		{
			float offset = 0.0f;
			if (offset = m_state->getPlayer()->intersectDown(brick))
			{

				m_state->flag = true;
				m_state->getPlayer()->m_pos_y += offset;

				// add sound event
				if (m_state->getPlayer()->m_vy > 1.0f)
					graphics::playSound(m_state->getFullAssetPath("trung-gach-a-96162.wav"), 0.1f);

				m_state->getPlayer()->m_vy = 0.0f;

				break;
			}
		}

		for (auto& brick : m_bricks)
		{
			float offset = 0.0f;
			if (offset = m_state->getPlayer()->intersectSideways(brick))
			{
				m_state->getPlayer()->m_pos_x += offset;

				m_state->getPlayer()->m_vx = 0.0f;
				m_state->getPlayer()->m_vy = 0.2f;

				break;
			}

		}


}


void Brick::update(float dt)
{
	checkCollisionsWithBricks();
	moveBrick(dt);
	GameObject::update(dt);
}

void Brick::draw()
{

	int i = 0;
	for (auto& brick : m_bricks)
	{
			Box& box = brick;
			std::string& name = m_brick_names[i];

			float x = box.m_pos_x + m_state->m_global_offset_x;
			float y = box.m_pos_y + m_state->m_global_offset_y;

			m_brick_brush.texture = m_state->getFullAssetPath(name);

			graphics::drawRect(x, y, m_brick_size, m_brick_size * 0.5f, m_brick_brush);

			if (m_state->m_debugging)
				graphics::drawRect(x, y, m_brick_size, m_brick_size * 0.5f, m_brick_brush_debug);
		}
}


void Brick::init()
{
	m_bricks.push_back(Box(-1, 9, 1, 0.5));
	m_brick_names.push_back("move_brick.png");


	m_brick_brush.outline_opacity = 0.0f;
	m_brick_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_brick_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_brick_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);
}


void Brick::moveBrick(float dt)
{
	float delta_time = dt / 1000.0f;

	// Stage 2 code: Acceleration-based velocity
	for (auto& brick : m_bricks) {
		int leftLim = -3.0f;
		int rightLim = 11.0f;

		if (brick.m_pos_x <= leftLim) {
			brick.m_pos_x = leftLim;
			m_bvx = 1.0f;

		}
		else if (brick.m_pos_x >= rightLim) {
			m_bvx = 0.0f;
			brick.m_pos_x = rightLim;
			m_bvx = -1.0f;
		}
		brick.m_pos_x += m_bvx * delta_time * 2;
	}

	// friction
	//m_bx -= 0.2f * m_bx / (0.1f + fabs(m_bx));

	// apply static friction threshold
	//if (fabs(m_bx) < 0.01f)
		//m_bx = 0.0f;

	// adjust horizontal position
	//m_bricks.front().m_pos_x += m_bx * delta_time;

}

