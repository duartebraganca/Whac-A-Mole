#ifndef PROJ_H
#define PROJ_H

#include <lcom/lcf.h>
#include <lcom/lab5.h>
#include <lcom/vbe.h>
#include <lcom/xpm.h>
#include <lcom/utils.h>

#include <stdbool.h>
#include <stdint.h>

#include "projDrivers/video/video.h"
#include "labDrivers/mouse/mouse.h"
#include "labDrivers/keyboard/keyboard.h"
#include "labDrivers/keyboard/kbc.h"
#include "labDrivers/keyboard/i8042.h"
#include "projDrivers/timer/i8254.h"
#include "utils/utils.h"
#include "gameLogic/game.h"
#include "uiElements/cursor.h"
#include "projDrivers/video/video.h"

extern unsigned int timer_counter;

int proj_main_loop(int argc, char* argv[]);
void handle_menu_input(game *game_state);
void handle_game_input(game *game_state);
void load(gameState state);

#endif
