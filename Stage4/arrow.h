#pragma once
#include "Box.h"
#include "gameobject.h"
#include <sgg/graphics.h>
#include "heart.h"
#include <list>

class Arrow : public Box, public GameObject {

	std::list<Box> m_arrows;
	std::vector<std::string> m_arrow_names;
	const float m_arrows_size = 1.0f;

	graphics::Brush m_arrows_brush;
	graphics::Brush m_arrows_brush_debug;

	float m_evx = -1;
	float m_evy = 1;

	float move;

	float leftlim;

	float pos_x;
	float pos_y;

	float m_arrowCreationTimer; // Χρονόμετρος για τη δημιουργία νέων τόξων
	float m_arrowCreationInterval; // Το διάστημα (σε δευτερόλεπτα) μεταξύ των δημιουργιών τόξων


	// detect collisions
	void checkCollisionsWithArrows();
	void moveArrows(float dt);

public:
	void update(float dt) override;
	void draw() override;
	void init() override;

	Arrow(std::string name,float x, float y,float mv,float ll,float timer) :
		GameObject(name), pos_x(x), pos_y(y), move(mv),leftlim(ll), m_arrowCreationInterval(timer){}


};
