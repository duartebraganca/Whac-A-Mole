#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>
#include <stdint.h>
#include "uiElements/cursor.h"
#include "proj.h"

typedef struct {
    float mouse_sensitivity;
    int difficulty;
} Settings;

extern Settings game_settings;

void draw_settings_menu();
void settings_input();
void update_settings(int mouse_sensitivity, int difficulty);

#endif // SETTINGS_H
