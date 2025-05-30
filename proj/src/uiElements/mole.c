#include "mole.h"
#include "uiElements/cursor.h"
#include "labDrivers/video/video_gr.h"
#include <stdlib.h>
#include <time.h>

// Global variables
mole moles[NUM_MOLES];
mole_game_config game_config = {MEDIUM, 0, 0, false};

// XPM pixmaps (you'll need to load these in load_allxpm())
extern uint8_t* moleUp_pixmap;
extern xpm_image_t moleUp_img;
extern uint8_t* moleDown_pixmap;
extern xpm_image_t moleDown_img;

// Mole positions on screen (adjust these based on your background)
static const mole_position mole_positions[NUM_MOLES] = {
    {150, 200},  
    {400, 200},  
    {650, 200},  
    {150, 400},  
    {400, 400},  
    {650, 400}   
};

// Time up durations for different difficulty levels (in game ticks/frames)
static const int time_up_durations[3][2] = {
    {180, 300}, // EASY 3-5 secs
    {120, 240}, // MEDIUM 2-4 secs
    {60, 180}   // HARD 1-3 secs
};

void moles_init(difficulty_level difficulty) {
    game_config.difficulty = difficulty;
    game_config.score = 0;
    game_config.moles_whacked = 0;
    game_config.game_over = false;

    srand(time(NULL));
    
    // init modes
    for (int i = 0; i < NUM_MOLES; i++) {
        moles[i].x = mole_positions[i].x;
        moles[i].y = mole_positions[i].y;
        moles[i].hammered = false;
        moles[i].visible = false;
        moles[i].time_up = 0;
        moles[i].current_time = 0;
        moles[i].animation_cycle_complete = false;
        
        // rand next appearance
        moles[i].next_appearance_time = rand() % 300 + 60; // 1-5 sec delay
    }
}

void moles_update() {
    if (game_config.game_over) return;
    
    for (int i = 0; i < NUM_MOLES; i++) {
        mole* currMole = &moles[i];
        
        if (!currMole->visible && !currMole->hammered) {
            // if mole hiding, check if its time to show up
            currMole->next_appearance_time--;
            if (currMole->next_appearance_time <= 0) {
                mole_appear(i);
            }
        }
        else if (currMole->visible && !currMole->hammered) {
            // if mole up, count down timer
            currMole->current_time++;
            // check if mole should go down
            if (currMole->current_time >= currMole->time_up) {
                // hide mole
                mole_hide(i);
                currMole->animation_cycle_complete = true;
                
                // check if mole was hit and trigger gameover if not
                if (!currMole->hammered) {
                    // Mole escaped! This could trigger game over or score penalty
                    printf("Mole %d escaped!\n", i);
                }
            }
        }
        else if (currMole->hammered) {
            currMole->current_time++;
            if (currMole->current_time >= 60) { // 1 sec delay
                mole_reset(i);
            }
        }
    }
}

void mole_appear(int mole_index) {
    if (mole_index < 0 || mole_index >= NUM_MOLES) return;
    
    mole* currMole = &moles[mole_index];
    currMole->visible = true;
    currMole->hammered = false;
    currMole->current_time = 0;
    currMole->animation_cycle_complete = false;
    
    // fetch dificulty time settings and randomize it
    int min_time = time_up_durations[game_config.difficulty][0];
    int max_time = time_up_durations[game_config.difficulty][1];
    currMole->time_up = rand() % (max_time - min_time + 1) + min_time;
}

void mole_hide(int mole_index) {
    if (mole_index < 0 || mole_index >= NUM_MOLES) return;
    
    moles[mole_index].visible = false;
    moles[mole_index].current_time = 0;
}

void mole_reset(int mole_index) {
    if (mole_index < 0 || mole_index >= NUM_MOLES) return;
    
    mole* currMole = &moles[mole_index];
    currMole->visible = false;
    currMole->hammered = false;
    currMole->current_time = 0;
    currMole->animation_cycle_complete = false;
    
    // rand next appearance time
    current_mole->next_appearance_time = rand() % 240 + 120; // 2-4 second delay
}

bool mole_check_collision(int16_t cursor_x, int16_t cursor_y) {
    if (!_cursor.click) return false; // Only check collision on click
    
    for (int i = 0; i < NUM_MOLES; i++) {
        mole* currMole = &moles[i];
        
        if (current_mole->visible && !current_mole->hammered) {
            // check cursor collision
            if (cursor_x >= currMole->x && 
                cursor_x <= currMole->x + MOLE_WIDTH &&
                cursor_y >= currMole->y && 
                cursor_y <= currMole->y + MOLE_HEIGHT) {
                
                //hit mole
                currMole->hammered = true;
                currMole->visible = false;
                currMole->current_time = 0;
                return true;
            }
        }
    }
    return false;
}

void moles_draw() {
    for (int i = 0; i < NUM_MOLES; i++) {
        mole* currMole = &moles[i];
        
        if (current_mole->visible && !current_mole->hammered) {
            // mole is up
            draw_xpm_transparent(moleUp_pixmap, &moleUp_img, 
                               currMole->x, currMole->y);
        } else {
            // mole is down
            draw_xpm_transparent(moleDown_pixmap, &moleDown_img, 
                               currMole->x, currMole->y);
        }
    }
}

bool moles_check_game_over() {
    for (int i = 0; i < NUM_MOLES; i++) {
        if (moles[i].animation_cycle_complete && !moles[i].hammered) {
            printf ("game over \n");
            return true; //mole escaped
        }
    }
    
    return false;
}

void moles_cleanup() {
    // reset moles
    for (int i = 0; i < NUM_MOLES; i++) {
        moles[i].visible = false;
        moles[i].hammered = false;
        moles[i].current_time = 0;
        moles[i].time_up = 0;
        moles[i].next_appearance_time = 0;
        moles[i].animation_cycle_complete = false;
    }

    game_config.game_over = false;
}


bool moles_is_game_over() {
    return game_config.game_over;
}

void moles_set_difficulty(difficulty_level difficulty) {
    game_config.difficulty = difficulty;
}
