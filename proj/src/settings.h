#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>
#include <stdint.h>
#include "uiElements/cursor.h"
#include "proj.h"
#include "labDrivers/video/video_gr.h"

//sensitivity buttons

#define SENSITIVITY_MINUS_X 150
#define SENSITIVITY_MINUS_Y 150
#define SENSITIVITY_MINUS_W 240
#define SENSITIVITY_MINUS_H 50

#define SENSITIVITY_PLUS_X 400
#define SENSITIVITY_PLUS_Y 150
#define SENSITIVITY_PLUS_W 240
#define SENSITIVITY_PLUS_H 50

//difficulty buttons

#define DIFFICULTY_EASY_X 150
#define DIFFICULTY_EASY_Y 250
#define DIFFICULTY_EASY_W 160
#define DIFFICULTY_EASY_H 50

#define DIFFICULTY_MEDIUM_X 315
#define DIFFICULTY_MEDIUM_Y 250
#define DIFFICULTY_MEDIUM_W 160
#define DIFFICULTY_MEDIUM_H 50

#define DIFFICULTY_HARD_X 490
#define DIFFICULTY_HARD_Y 250
#define DIFFICULTY_HARD_W 160
#define DIFFICULTY_HARD_H 50

//back to menu button

#define BACK_TO_MENU_X 150
#define BACK_TO_MENU_Y 0
#define BACK_TO_MENU_W 500
#define BACK_TO_MENU_H 50


typedef struct {
    float mouse_sensitivity;
    int difficulty;
} Settings;

extern Settings game_settings;

void draw_settings_menu();
void update_settings(int mouse_sensitivity, int difficulty);

#endif // SETTINGS_H
