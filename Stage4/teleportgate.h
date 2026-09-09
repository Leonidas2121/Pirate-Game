#pragma once
#include "Box.h"
#include "gameobject.h"
#include <sgg/graphics.h>

class TeleportGate : public Box, public GameObject {




	std::vector<Box> m_teleportgates;
	std::vector<std::string> m_teleportgate_names;

	const float m_teleportgates_size = 1.6f;

	graphics::Brush m_teleportgates_brush;
	graphics::Brush m_teleportgates_brush_debug;


	// detect collisions


	void checkCollisionsWithTeleportGates();

public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	TeleportGate(std::string name) : GameObject(name) {}


};
