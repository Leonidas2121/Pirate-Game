#include "branch.h"
#include "player.h"
#include "util.h"


void Branch::checkCollisionsWithBranch()
{

	for (auto& branch : m_branches)
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectDown(branch))
		{
			m_state->getPlayer()->m_pos_y += offset;

			m_state->getPlayer()->m_vy = 0.0f;

			break;
		}
	}

	for (auto& branch : m_branches)
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectSideways(branch))
		{
			m_state->getPlayer()->m_pos_x += offset;

			m_state->getPlayer()->m_vx = 0.0f;
			break;
		}

	}


}


void Branch::update(float dt)
{
	checkCollisionsWithBranch();
	GameObject::update(dt);
}

void Branch::draw()
{
	for (int i = 0; i < m_branches.size(); i++)
	{

		Box& box = m_branches[i];
		std::string& name = m_branch_names[i];

		float x = box.m_pos_x + m_state->m_global_offset_x;
		float y = box.m_pos_y + m_state->m_global_offset_y;

		m_branch_brush.texture = m_state->getFullAssetPath(name);

		graphics::drawRect(x, y, m_branch_size * 0.2f, m_branch_size, m_branch_brush);

		if (m_state->m_debugging)
			graphics::drawRect(x, y, m_branch_size * 0.2f, m_branch_size, m_branch_brush_debug);
	}
}


void Branch::init()
{
	m_branches.push_back(Box(26.5, 1, -1, -1));
	m_branches.push_back(Box(26.5, 2, -1, -1));
	m_branches.push_back(Box(26.5, 3, 0, 1));
	m_branches.push_back(Box(26.5, 4, 0, 1));
	m_branches.push_back(Box(26.5, 5, 0, 1));
	m_branches.push_back(Box(26.5, 6, 0, 1));
	m_branches.push_back(Box(26.5, 7, 0, 1));
	m_branches.push_back(Box(26.5, 8, 0, 1));






	m_branch_names.push_back("Chain.png");
	m_branch_names.push_back("Chain.png");
	m_branch_names.push_back("Chain.png");
	m_branch_names.push_back("Chain.png");
	m_branch_names.push_back("Chain.png");
	m_branch_names.push_back("Chain.png");
	m_branch_names.push_back("Chain.png");
	m_branch_names.push_back("Chain.png");



	m_branch_brush.outline_opacity = 0.0f;
	m_branch_brush_debug.fill_opacity = 0.1f;
	//SETCOLOR(m_brick_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	//SETCOLOR(m_brick_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);
}