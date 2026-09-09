#pragma once
#include "Box.h"
#include "gameobject.h"
#include <sgg/graphics.h>
#include "heart.h"

class Spike : public Box, public GameObject {




	std::vector<Box> m_spikes;
	std::vector<std::string> m_spike_names;
	const float m_spike_size = 1.0f;

	graphics::Brush m_spike_brush;
	graphics::Brush m_spike_brush_debug;


	// detect collisions
	void checkCollisionsWithSpikes();

public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	Spike(std::string name) : GameObject(name) {}


};
