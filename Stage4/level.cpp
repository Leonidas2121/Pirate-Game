#include "level.h"
#include <sgg/graphics.h>
#include "player.h"
#include "util.h"

void Level::update(float dt)
{

	//if (m_state->you_win || m_state->zero_heart)
		//graphics::stopMusic();

	if (m_state->getPlayer()->isActive())
		m_state->getPlayer()->update(dt);

	if (m_state->getBlock()->isActive())
		m_state->getBlock()->update(dt);

	if (m_state->getSpike()->isActive())
		m_state->getSpike()->update(dt);

	if (m_state->getBrick()->isActive())
		m_state->getBrick()->update(dt);

	if (m_state->getTeleportGate()->isActive())
		m_state->getTeleportGate()->update(dt);

	if (m_state->getEnemy()->isActive())
		m_state->getEnemy()->update(dt);

	if (m_state->getEnemy2()->isActive())
		m_state->getEnemy2()->update(dt);


	if (m_state->getEnemy3()->isActive())
		m_state->getEnemy3()->update(dt);

	if (m_state->getTreausre()->isActive())
		m_state->getTreausre()->update(dt);

	if (m_state->getKey()->isActive())
		m_state->getKey()->update(dt);

	if (m_state->getArrow()->isActive())
		m_state->getArrow()->update(dt);

	if (m_state->getArrow2()->isActive())
		m_state->getArrow2()->update(dt);

	if (m_state->getHeart1()->isActive())
		m_state->getHeart1()->update(dt);

	if (m_state->getHeart2()->isActive())
		m_state->getHeart2()->update(dt);

	if (m_state->getHeart3()->isActive())
		m_state->getHeart3()->update(dt);

	if (m_state->getBranch()->isActive())
		m_state->getBranch()->update(dt);

	if (m_state->getText()->isActive())
		m_state->getText()->update(dt);

	if (m_state->getTreasureMap()->isActive())
		m_state->getTreasureMap()->update(dt);

	if ((m_state->getHeart1()->situation == 1)) {
		float p = 0.5f + fabs(cos(graphics::getGlobalTime() / 200.0f));

		SETCOLOR(m_brush_background.fill_color, p, p, p);
		
	}

}

void Level::draw()
{
	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasHeight();
	
	float offset_x = m_state->m_global_offset_x / 2.0f + w/2.0f;
	float offset_y = m_state->m_global_offset_y / 2.0f + h/2.0f;

	//draw background
	graphics::drawRect(offset_x, offset_y, 8.0f*w, 4.0f*w, m_brush_background);	

	// draw player
	if (m_state->getPlayer()->isActive())
		m_state->getPlayer()->draw();

	// draw blocks
	if (m_state->getBlock()->isActive())
		m_state->getBlock()->draw();
	
	if (m_state->getSpike()->isActive())
		m_state->getSpike()->draw();
	
	if (m_state->getBrick()->isActive())
		m_state->getBrick()->draw();

	if (m_state->getTeleportGate()->isActive())
		m_state->getTeleportGate()->draw();

	if (m_state->getEnemy()->isActive())
		m_state->getEnemy()->draw();

	if (m_state->getEnemy2()->isActive())
		m_state->getEnemy2()->draw();

	if (m_state->getEnemy3()->isActive())
		m_state->getEnemy3()->draw();

	if (m_state->getTreausre()->isActive())
		m_state->getTreausre()->draw();

	if (m_state->getKey()->isActive())
		m_state->getKey()->draw();

	if (m_state->getArrow()->isActive())
		m_state->getArrow()->draw();

	if (m_state->getArrow2()->isActive())
		m_state->getArrow2()->draw();

	if (m_state->getHeart1()->isActive())
		m_state->getHeart1()->draw();

	if (m_state->getHeart2()->isActive())
		m_state->getHeart2()->draw();

	if (m_state->getHeart3()->isActive())
		m_state->getHeart3()->draw();

	if (m_state->getBranch()->isActive())
		m_state->getBranch()->draw();

	if (m_state->getText()->isActive())
		m_state->getText()->draw();

	if (m_state->getTreasureMap()->isActive())
		m_state->getTreasureMap()->draw();
}

void Level::init()
{
	// Stage 1
	for (auto p_gob : m_static_objects)
		if (p_gob) p_gob->init();

	for (auto p_gob : m_dynamic_objects)
		if (p_gob) p_gob->init();


	// initialize some collidable blocks here.
	// normally, you should build a Block class 
	// and automate the process more.



}



Level::~Level()
{
	for (auto p_go : m_static_objects)
		delete p_go;
	for (auto p_go : m_dynamic_objects)
		delete p_go;
	setActive(false);
}
