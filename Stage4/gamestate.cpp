#include "gamestate.h"
#include "level.h"
#include "player.h"
#include "util.h"
#include <thread>
#include <chrono>
#include <iostream>
using namespace std::chrono_literals;

GameState::GameState() {

}


GameState::~GameState()
{
	if (m_current_level)
		delete m_current_level;
}

GameState* GameState::getInstance()
{
	if (!m_unique_instance)
	{
		m_unique_instance = new GameState();
	}
	return m_unique_instance;
}

bool GameState::init()
{
	std::cout <<status;
	if (status == STATUS_PLAYING) {
		m_current_level = new Level("1.lvl");
		m_current_level->init();

		m_player = new Player("Player");
		m_player->init();

		m_block = new Block("Block");
		m_block->init();

		m_spike = new Spike("Spike");
		m_spike->init();

		m_brick = new Brick("Brick");
		m_brick->init();

		m_teleportgate = new TeleportGate("TeleportGate");
		m_teleportgate->init();

		m_enemy = new Enemy("Enemy", -10.0f, -1.0f, -8.0f, 3.13f);
		m_enemy->init();

		m_enemy2 = new Enemy("Enemy2", 1.0f, 8.0f, 2.0f, 3.13f);
		m_enemy2->init();

		m_enemy3 = new Enemy("Enemy3", 10.0f, 17.0f, 10.0f, 3.13f);
		m_enemy3->init();

		m_treasure = new Treasure("Treasure");
		m_treasure->init();

		m_key = new Key("Key");
		m_key->init();

		m_arrow = new Arrow("Arrow", 13.0f, 8.0f, 2.0f, -3.0f, 5.0f);
		m_arrow->init();

		m_arrow2 = new Arrow("Arrow", 18.0f, 2.0f, 4.0f, -10.0f, 2.0f);
		m_arrow2->init();

		m_heart1 = new Heart("Heart1", getCanvasWidth() / 1.4f, getCanvasHeight() / 8.0f);
		m_heart1->init();

		m_heart2 = new Heart("Heart2", getCanvasWidth() / 1.4f + 0.5f, getCanvasHeight() / 8.0f);
		m_heart2->init();

		m_heart3 = new Heart("Heart3", getCanvasWidth() / 1.4f + 1.0f, getCanvasHeight() / 8.0f);
		m_heart3->init();

		m_branch = new Branch("Key");
		m_branch->init();

		m_text = new Text("Text1");
		m_text->init();

		m_treasuremap = new TreasureMap("TreasureMap");
		m_treasuremap->init();

		graphics::preloadBitmaps(getAssetDir());
		graphics::setFont(m_asset_path + "OpenSans-Regular.ttf");
	}

	

	return true;
}

void GameState::drawStartScreen()
{

	graphics::Brush background;
	background.texture = getFullAssetPath("Abstract Brown Dark Brown Around Edges Photography Backdrop J-0442.png");
	float w = getCanvasWidth();
	float h = getCanvasHeight();


	//draw background
	graphics::drawRect(w / 2.0f, h / 2.0f, w, h, background);
	graphics::setFont(getFullAssetPath("OpenSans-Regular.ttf"));
	graphics::Brush text;
	SETCOLOR(text.fill_color, 0.0f, 0.0f, 0.0f);
	char info[40];
	sprintf_s(info, "Press ENTER to play");
	graphics::drawText(getCanvasWidth() / 3.3f, getCanvasHeight() / 2.0f, 0.3f, info, text);
}

void GameState::drawLevelScreen()
{
	if (!m_current_level)
		return;

	m_current_level->draw();
}

void GameState::draw()
{
	if (status == STATUS_START) {
		drawStartScreen();
	}
	else {
		drawLevelScreen();
	}

}

void GameState::updateStartScreen(float dt)
{
	static bool musicStarted = false; // ????????? ??? ?? ???????? ??? ? ???? ???? ?????????

	if (!musicStarted) {
		graphics::playMusic(getFullAssetPath("pan-captain-hook-theme-33481.wav"), 0.5f);
		musicStarted = true;
	}

	if (graphics::getKeyState(graphics::SCANCODE_RETURN)) {
		status = STATUS_PLAYING;
		graphics::stopMusic();
		graphics::playMusic(getFullAssetPath("Epic pirate battle music - Treacherous Waters (mp3cut.net).wav"), 0.05f);

	}

	if (m_heart1 == nullptr || !m_heart1)
		return
	
	delete m_heart1;
}


void GameState::updateLevelScreen(float dt)
{
	//graphics::playMusic(getFullAssetPath("Epic pirate battle music - Treacherous Waters (mp3cut.net).wav"), 0.5f);
	//if (you_win)
		//graphics::stopMusic();
	if (one_time) {
		init();
		one_time = false;
	}

	
	if (!m_current_level)
		return;

	m_current_level->update(dt);

	m_debugging = graphics::getKeyState(graphics::SCANCODE_0);

	
}






void GameState::update(float dt)
{
	// Skip an update if a long delay is detected 
	// to avoid messing up the collision simulation
	if (dt > 500) // ms
		return;

	// Avoid too quick updates
	float sleep_time = std::max(17.0f - dt, 0.0f);
	if (sleep_time > 0.0f)
	{
		std::this_thread::sleep_for(std::chrono::duration<float, std::milli>(sleep_time));
	}
	if (status == STATUS_START) {
		updateStartScreen(dt);
	}
	else {
		updateLevelScreen(dt);
	}
	



}

std::string GameState::getFullAssetPath(const std::string& asset)
{
	return m_asset_path + asset;
}

std::string GameState::getAssetDir()
{
	return m_asset_path;
}

GameState* GameState::m_unique_instance = nullptr;
