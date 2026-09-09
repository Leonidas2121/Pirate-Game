#include "text.h"
#include "util.h"
#include "player.h"
#include "timer.h"

void Text::update(float dt)
{

        GameObject::update(dt);
    
}

void Text::draw()
{

    if (m_state->player_has_map) {
        sprintf_s(info, "M");
        SETCOLOR(m_text_brush.fill_color, 255.0f, 255.0f, 255.0f);
        graphics::drawText(m_state->getCanvasWidth() / 1.08f, m_state->getCanvasHeight() / 1.08f, 0.2f, info, m_text_brush);

        if (m_state->getPlayer()->m_pos_x >= 29.2f && m_state->getPlayer()->m_pos_y <= 8.15f && m_state->getPlayer()->m_pos_y >= 6.0f && m_state->statment < 6) {
            sprintf_s(info, "PRESS Q");
            SETCOLOR(m_text_brush.fill_color, 255.0f, 255.0f, 255.0f);
            graphics::drawText(m_state->getCanvasWidth() / 1.8f, m_state->getCanvasHeight() / 1.4f, 0.1f, info, m_text_brush);
        }
    }

    if (m_state->getPlayer()->m_pos_x <= -14.23f && m_state->getPlayer()->m_pos_y <= 2.15f && m_state->statment < 3) {
        sprintf_s(info, "PRESS Q");
        SETCOLOR(m_text_brush.fill_color, 255.0f, 255.0f, 255.0f);
        graphics::drawText(m_state->getCanvasWidth() / 2.8f, m_state->getCanvasHeight() / 1.4f, 0.1f, info, m_text_brush);
    }

    if (m_state->zero_heart) {
         graphics::stopMusic();
        std::string& name = m_text_names[0];

        m_text_brush2.texture = m_state->getFullAssetPath(name);

        graphics::drawRect(m_state->getCanvasWidth() / 2.0f, m_state->getCanvasHeight() / 2.0f, m_text_size * 3.0f, m_text_size * 2.5f, m_text_brush2);

        if (m_state->m_debugging)
            graphics::drawRect(m_state->getCanvasWidth() / 2.0f, m_state->getCanvasHeight() / 2.0f, m_text_size * 3.0f, m_text_size * 2.5f, m_text_brush_debug);

        static bool soundStarted = false;
        static Timer delayTimer(1.0f, Timer::TIMER_ONCE); // Εδώ αρχικοποιούμε τον Timer έξω από το if, ώστε να μην αρχικοποιείται κάθε φορά που εκτελείται το block του if

        if (!soundStarted && !delayTimer.isRunning()) { // Ελέγχουμε επίσης αν ο Timer τρέχει
            delayTimer.start(); // Ξεκινάμε τον Timer μόνο αν δεν τρέχει ήδη
        }

        // Αφού περάσει ο ένας χρόνος, ξεκινάμε τον ήχο
        if (delayTimer.isRunning() && float(delayTimer) >= 1.0f) { // Ελέγχουμε αν ο Timer τελείωσε και αν έχει περάσει το ένα δευτερόλεπτο
            graphics::playSound(m_state->getFullAssetPath("Game Over Sound Effects High Quality (mp3cut.net).wav"), 1.0f);
            soundStarted = true;
        }

        if (graphics::getKeyState(graphics::SCANCODE_R)) {
            m_state->status = m_state->STATUS_START;
        }
    }

    if (m_state->you_win) {
        graphics::stopMusic();
        std::string& name = m_text_names[1];
        SETCOLOR(m_text_brush.fill_color, 255.0f, 215.0f, 0.0f);
        m_text_brush.texture = m_state->getFullAssetPath(name);

        graphics::drawRect(m_state->getCanvasWidth() / 2.2f, m_state->getCanvasHeight() / 2.0f, m_text_size * 2.0f, m_text_size * 1.0f, m_text_brush);

        if (m_state->m_debugging)
            graphics::drawRect(m_state->getCanvasWidth() / 2.0f, m_state->getCanvasHeight() / 2.0f, m_text_size * 3.0f, m_text_size * 2.5f, m_text_brush_debug);

        static bool soundStarted = false;
        if (!soundStarted) {
            graphics::playSound(m_state->getFullAssetPath("treasuresoundeffect.wav"), 1.3f);
            soundStarted = true;
        }
       // static Timer delayTimer(1.0f, Timer::TIMER_ONCE); // Εδώ αρχικοποιούμε τον Timer έξω από το if, ώστε να μην αρχικοποιείται κάθε φορά που εκτελείται το block του if

        //if (!soundStarted && !delayTimer.isRunning()) { // Ελέγχουμε επίσης αν ο Timer τρέχει
            //delayTimer.start(); // Ξεκινάμε τον Timer μόνο αν δεν τρέχει ήδη
        //}

        // Αφού περάσει ο ένας χρόνος, ξεκινάμε τον ήχο
       // if (delayTimer.isRunning() && float(delayTimer) >= 1.0f) { // Ελέγχουμε αν ο Timer τελείωσε και αν έχει περάσει το ένα δευτερόλεπτο
       
        // soundStarted = true;
     //}


     // if (m_state->m_debugging)
            // graphics::drawText(m_state->getCanvasWidth() / 2.0f, m_state->getCanvasHeight() / 2.0f, 60, info, m_text_brush_debug);
        // else
            // graphics::drawText(m_state->getCanvasWidth() / 11.3f, m_state->getCanvasHeight() / 2.0f, 1.0f, info, m_text_brush);
    }

}

void Text::init()
{
   // bool f =  graphics::setFont(m_state->getFullAssetPath("OpenSans-Regular.ttf"));
   // std::cout << f;
    m_text_names.push_back("game-over-white-red-b-801822.png");
    m_text_names.push_back("456-4568521_you-win-png-transparent-png.png");
    m_text_brush.outline_opacity = 0.0f;
    m_text_brush2.outline_opacity = 0.0f;
    m_text_brush_debug.fill_opacity = 0.1f;
   // SETCOLOR(m_text_brush.fill_color, 255.0f, 0.0f, 0.0f);
    SETCOLOR(m_text_brush_debug.outline_color, 255.0f, 0.0f, 0.0f);
}