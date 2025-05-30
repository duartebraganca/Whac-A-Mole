#include "mole.h"
#include "uiElements/cursor.h"
#include "labDrivers/video/video_gr.h"
#include <stdlib.h>
#include <time.h>

mole moles[MOLE_NUM];
mole_game_config game_config = {MEDIUM, false, false}; //RN ITS HARD CODED, MAKE IT SO IT IMPORTS FROM SETTINGS

extern uint8_t* moleUp_pixmap;
extern xpm_image_t moleUp_img;
extern uint8_t* moleDown_pixmap;
extern xpm_image_t moleDown_img;
// ADD BG PIXMAP HERE


static const mole_position mole_positions[MOLE_NUM] = {
    {150, 200}, {400, 200}, {650, 200},
    {150, 400}, {400, 400}, {650, 400}
};

static const int time_up_durations[3][2] = {
    {180, 300}, // EASY 3-5 secs
    {120, 240}, // MEDIUM 2-4 secs
    {60, 180}   // HARD 1-3 secs
};

// NEW: Draw the complete game background
void moles_draw_game_background() {
    // REPLACE WITH BG XPM
    vg_draw_rectangle(0, 0, 1024, 768, 0x000000); // 1024 × 768 rez
    
    for (int i = 0; i < MOLE_NUM; i++) {
        mole_draw_background(i);
    }
}

void mole_draw_background(int mole_index) {
    if (mole_index < 0 || mole_index >= MOLE_NUM) return;
    
    mole* m = &moles[mole_index];
    vg_draw_rectangle(m->x, m->y, MOLE_WIDTH, MOLE_HEIGHT, 0x228B22); //REPLACE WITH BG XPM
}

// Single function to draw mole in specific state
void mole_draw_state(int mole_index, bool up_state) {
    if (mole_index < 0 || mole_index >= MOLE_NUM) return;
    
    mole* m = &moles[mole_index];
    
    mole_draw_background(mole_index);
    if (up_state) {
        draw_xpm_transparent(moleUp_pixmap, &moleUp_img, m->x, m->y);
    } else {
        draw_xpm_transparent(moleDown_pixmap, &moleDown_img, m->x, m->y);
    }
}

void moles_init(difficulty diff) {
    game_config.difficulty = diff;
    game_config.game_over = false;
    game_config.player_won = false;
    
    srand(time(NULL));

    moles_draw_game_background();
    
    // init all moles in down state
    for (int i = 0; i < MOLE_NUM; i++) {
        moles[i].x = mole_positions[i].x;
        moles[i].y = mole_positions[i].y;
        moles[i].state = MOLE_DOWN;
        moles[i].timer = 0;
        moles[i].next_up_time = rand() % 300 + 60; // get up randomly at 1-5 secs
        moles[i].time_to_stay_up = 0;
    }
    
    // Now draw all moles in their initial state
    moles_draw_all();
}

void moles_update() {
    if (game_config.game_over) return;
    
    for (int i = 0; i < MOLE_NUM; i++) {
        mole* m = &moles[i];
        
        switch (m->state) {
            case MOLE_DOWN:
                m->timer++;
                // check if its time to switch to upstate
                if (m->timer >= m->next_up_time) {
                    // FIXED: State transition with proper drawing
                    m->state = MOLE_UP;
                    m->timer = 0;
                    
                    // stay up based on dificulty chosen
                    int min_time = time_up_durations[game_config.difficulty][0];
                    int max_time = time_up_durations[game_config.difficulty][1];
                    m->time_to_stay_up = rand() % (max_time - min_time + 1) + min_time;
                    
                    // Draw the mole in up state (background is drawn in mole_draw_state)
                    mole_draw_state(i, true);
                }
                break;
                
            case MOLE_UP:
                m->timer++;
                // check if user was too slow
                if (m->timer >= m->time_to_stay_up) {
                    // FIXED: Smooth transition to down state
                    m->state = MOLE_DOWN;
                    m->timer = 0;
                    m->next_up_time = rand() % 240 + 120; // random 2-4 sec delay
                    
                    // Draw mole in down state
                    mole_draw_state(i, false);
                    
                    // game over
                    game_config.game_over = true;
                    game_config.player_won = false;
                    return;
                }
                break;
                
            case MOLE_HIT:
                m->timer++;
                // Keep mole down for 1 second after being hit
                if (m->timer >= 60) { 
                    // reset to down state
                    m->state = MOLE_DOWN;
                    m->timer = 0;
                    m->next_up_time = rand() % 240 + 120; // random 2-4 sec delay
                    
                    // FIXED: Ensure proper redraw (background is handled in mole_draw_state)
                    mole_draw_state(i, false);
                }
                break;
        }
    }
}

bool mole_check_collision(int16_t cursor_x, int16_t cursor_y) {
    if (!_cursor.click) 
        return false;
    
    for (int i = 0; i < MOLE_NUM; i++) {
        mole* m = &moles[i];
        
        // check if mole is whacked
        if (m->state == MOLE_UP) {
            if (cursor_x >= m->x && cursor_x <= m->x + MOLE_WIDTH &&
                cursor_y >= m->y && cursor_y <= m->y + MOLE_HEIGHT) {
                
                // update state to hit if true
                m->state = MOLE_HIT;
                m->timer = 0;
                
                // FIXED: Single draw call with proper background handling
                mole_draw_state(i, false);
                
                return true;
            }
        }
    }
    return false;
}

void moles_draw_all() {
    for (int i = 0; i < MOLE_NUM; i++) {
        mole* m = &moles[i];
        
        switch (m->state) {
            case MOLE_DOWN:
            case MOLE_HIT:
                mole_draw_state(i, false); // draw down
                break;
            case MOLE_UP:
                mole_draw_state(i, true);   // draw up
                break;
        }
    }
}

void moles_cleanup() {

    moles_draw_game_background();
    
    // Reset all mole states
    for (int i = 0; i < MOLE_NUM; i++) {
        moles[i].state = MOLE_DOWN;
        moles[i].timer = 0;
        moles[i].next_up_time = 0;
        moles[i].time_to_stay_up = 0;
    }
    
    game_config.game_over = false;
    game_config.player_won = false;
}

bool moles_is_game_over() {
    return game_config.game_over;
}

bool moles_player_won() {
    return game_config.player_won;
}

void moles_set_player_won() {
    game_config.game_over = true;
    game_config.player_won = true;
}

void moles_set_difficulty(difficulty diff) {
    game_config.difficulty = diff;
}
