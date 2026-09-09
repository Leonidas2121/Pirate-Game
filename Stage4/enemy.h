#pragma once
#include "Box.h"
#include "gameobject.h"
#include "heart.h"
#include <list>
#include <sgg/graphics.h>

class Enemy : public Box, public GameObject {

	std::list<Box> m_enemys;
	std::vector<std::string> m_enemy_names;
	const float m_enemys_size = 1.0f;

	graphics::Brush m_enemys_brush;
	graphics::Brush m_enemys_brush_debug;

	float m_evx = 1;
	//float m_evy = 1;

	float leftlim;
	float rightlim;

	float pos_x;
	float pos_y;

	// detect collisions
	void checkCollisionsWithEnemys();
	void moveEnemys(float dt);

public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	Enemy(std::string name,float ll,float rl,float x,float y ) : GameObject(name), leftlim(ll), rightlim(rl), pos_x(x), pos_y(y) {}


};
