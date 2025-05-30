#ifndef _GAME_H_
#define _GAME_H_

#include <lcom/lcf.h>
#include <lcom/lab5.h>
#include <lcom/vbe.h>
#include <lcom/xpm.h>
#include <lcom/utils.h>

#include <stdbool.h>
#include <stdint.h>

#include "uiElements/cursor.h"
#include "settings.h"

typedef enum {
    MENU_STATE,
    MAIN_GAME_STATE,
    SETTINGS_STATE,
    //RULES_STATE,
    EXIT_STATE
} gameState;

typedef struct {
    gameState currState;
    bool running; 
} game;

void handle_menu_input (game *game_);
void handle_game_input (game *game_);
void handle_settings_input (game *game_);
//void handle_rules_input (game *game_);


void load(gameState state);
#endif
