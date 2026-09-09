#pragma once

#include <string>



class GameState
{
private:

	int counter = 0;
	
	bool one_time = true;

	static GameState* m_unique_instance;

	const std::string m_asset_path = "assets\\";

	const float m_canvas_width = 6.0f;
	const float m_canvas_height = 6.0f;


	class Level* m_current_level = 0;
	class Player* m_player = 0;
	class Block* m_block = 0;
	class Spike* m_spike = 0;
	class Brick* m_brick = 0;
	class TeleportGate* m_teleportgate = 0;
	class Enemy* m_enemy = 0;
	class Enemy* m_enemy2 = 0;
	class Enemy* m_enemy3 = 0;
	class Treasure* m_treasure = 0;
	class Key* m_key = 0;
	class Arrow* m_arrow = 0;
	class Arrow* m_arrow2 = 0;
	class Heart* m_heart1 = 0;
	class Heart* m_heart2 = 0;
	class Heart* m_heart3 = 0;
	class Branch* m_branch = 0;
	class Text* m_text = 0;
	class TreasureMap* m_treasuremap = 0;

	GameState();

	void updateStartScreen(float dt);
	void updateLevelScreen(float dt);

	void drawStartScreen();
	void drawLevelScreen();

public:

	typedef enum { STATUS_START, STATUS_PLAYING } status_t;
	status_t status = STATUS_START;

	float m_global_offset_x = 0.0f;
	float m_global_offset_y = 0.0f;
	bool player_has_key = false;
	bool flag = false;
	bool flag2 = true;
	bool zero_heart = false;
	int statment = 0;
	bool m_debugging = false;
	bool you_win = false;
	bool player_has_map = false;

public:
	~GameState();
	static GameState* getInstance();

	bool init();
	void draw();
	void update(float dt);

	std::string getFullAssetPath(const std::string& asset);
	std::string getAssetDir();

	float getCanvasWidth() { return m_canvas_width; }
	float getCanvasHeight() { return m_canvas_height; }

	class Player* getPlayer() { return m_player; }
	class Block* getBlock() { return m_block; }
	class Spike* getSpike() { return m_spike; }
	class Brick* getBrick() { return m_brick; }
	class TeleportGate* getTeleportGate() { return m_teleportgate; }
	class Enemy* getEnemy() { return m_enemy; }
	class Enemy* getEnemy2() { return m_enemy2; }
	class Enemy* getEnemy3() { return m_enemy3; }
	class Treasure* getTreausre() { return m_treasure; }
	class Key* getKey() { return m_key; }
	class Arrow* getArrow() { return m_arrow; }
	class Arrow* getArrow2() { return m_arrow2; }
	class Heart* getHeart1() { return m_heart1; }
	class Heart* getHeart2() { return m_heart2; }
	class Heart* getHeart3() { return m_heart3; }
	class Branch* getBranch() { return m_branch; }
	class Text* getText() { return m_text; }
	class TreasureMap* getTreasureMap() { return m_treasuremap; }
};