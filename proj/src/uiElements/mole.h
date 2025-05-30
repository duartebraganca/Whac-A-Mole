#ifndef _MOLE_H_
#define _MOLE_H_

#include <stdint.h>
#include <stdbool.h>
#include "labDrivers/video/video_gr.h"
#include <lcom/lcf.h>
#include "../projDrivers/video/video.h"
#include "../labDrivers/mouse/mouse.h"  

#define MOLE_NUM 6 
#define MOLE_WIDTH 256
#define MOLE_HEIGHT 256

// Simplified mole states
typedef enum {
    MOLE_DOWN,  
    MOLE_UP,   
    MOLE_HIT    
} mole_state;

typedef enum {
    EASY = 0,
    MEDIUM = 1,
    HARD = 2
} difficulty;

typedef struct {
    int16_t x, y;
    mole_state state;
    int timer;                   
    int next_up_time;            // when to go from DOWN to UP
    int time_to_stay_up;         // how long to stay UP
} mole;

typedef struct {
    int16_t x, y;
} mole_position;

typedef struct {
    difficulty difficulty;
    bool game_over;
    bool player_won;
} mole_game_config;


extern mole moles[MOLE_NUM];
extern mole_game_config game_config;

void moles_init(difficulty diff);
void moles_update();
bool mole_check_collision(int16_t cursor_x, int16_t cursor_y);
void moles_draw_all();
void moles_cleanup();

bool moles_is_game_over();
bool moles_player_won();
void moles_set_player_won();
void moles_set_difficulty(difficulty diff);
void mole_draw_background(int mole_index); 

#endif
