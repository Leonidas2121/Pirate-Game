#pragma once
#include "gameobject.h"
#include <vector>
#include <list>
#include <string>
#include <sgg/graphics.h>
#include "player.h"
#include "block.h"
#include "spike.h"
#include "brick.h"
#include "enemy.h"
#include "teleportgate.h"
#include "treasure.h"
#include "key.h"
#include "arrow.h"
#include "heart.h"
#include "branch.h"
#include "text.h"
#include "treasuremap.h"


class Level : public GameObject
{

	graphics::Brush m_brush_background;

	std::vector<GameObject*> m_static_objects;
	std::list<GameObject*> m_dynamic_objects;

	// add some collidable blocks

	float m_center_x = 5.0f;
	float m_center_y = 5.0f;

	// dedicated method to draw a block

public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	Level(const std::string& name = "Level0") : GameObject(name)
	{
		m_brush_background.outline_opacity = 0.0f;
		m_brush_background.texture = m_state->getFullAssetPath("IMG_20240202_214426_740.png");


	}
	~Level() override;
};