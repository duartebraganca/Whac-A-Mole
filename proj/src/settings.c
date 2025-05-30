#include "settings.h"
#include "uiElements/cursor.h"
#include "projDrivers/video/video.h"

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
#define BACK_TO_MENU_Y 450
#define BACK_TO_MENU_W 500
#define BACK_TO_MENU_H 50


// variavel settings, sensibilidade 1 e dificuldade 1: easy
Settings game_settings = {1.0, 1};


void draw_settings_menu() {
    vg_draw_rectangle(0, 0, h_res, v_res, 0xFFFFFF); // background

    drawImage(quit_button_pixmap, &quit_button_img, SENSITIVITY_MINUS_X, SENSITIVITY_MINUS_Y); // sensitivity minus
    vg_draw_rectangle(SENSITIVITY_PLUS_X, SENSITIVITY_PLUS_Y, SENSITIVITY_PLUS_W, SENSITIVITY_PLUS_H, 0xAAAAAA); // sensitivity plus

    vg_draw_rectangle(DIFFICULTY_EASY_X, DIFFICULTY_EASY_Y, DIFFICULTY_EASY_W, DIFFICULTY_EASY_H, 0xAAAAAA); // difficulty easy
    vg_draw_rectangle(DIFFICULTY_MEDIUM_X, DIFFICULTY_MEDIUM_Y, DIFFICULTY_MEDIUM_W, DIFFICULTY_MEDIUM_H, 0xAAAAAA); // difficulty medium
    vg_draw_rectangle(DIFFICULTY_HARD_X, DIFFICULTY_HARD_Y, DIFFICULTY_HARD_W, DIFFICULTY_HARD_H, 0xAAAAAA); // difficulty hard

    vg_draw_rectangle(BACK_TO_MENU_X, BACK_TO_MENU_Y, BACK_TO_MENU_W, BACK_TO_MENU_H, 0xAAAAAA); // botao pa voltar para o menu
}

void settings_input(cursor _cursor) {
    if (_cursor.click) { 
        if (cursor_inside_box(SENSITIVITY_MINUS_X, SENSITIVITY_MINUS_Y, SENSITIVITY_MINUS_W, SENSITIVITY_MINUS_H)) {
            game_settings.mouse_sensitivity -= 0.05;
            if (game_settings.mouse_sensitivity < 0.3) { 
                game_settings.mouse_sensitivity = 0.3;
            }
            printf("sensitivity decreased: %.3f\n", game_settings.mouse_sensitivity);
        } else if (cursor_inside_box(SENSITIVITY_PLUS_X, SENSITIVITY_PLUS_Y, SENSITIVITY_PLUS_W, SENSITIVITY_PLUS_H)) {
            if (game_settings.mouse_sensitivity > 3) { 
                game_settings.mouse_sensitivity = 3;
            }
            game_settings.mouse_sensitivity += 0.05;
            printf("sensitivity increased: %.3f\n", game_settings.mouse_sensitivity);
        } else if (cursor_inside_box(DIFFICULTY_EASY_X, DIFFICULTY_EASY_Y, DIFFICULTY_EASY_W, DIFFICULTY_EASY_H)) {
            game_settings.difficulty = 1;
            printf("difficulty set to Easy: %d\n", game_settings.difficulty);
        } else if (cursor_inside_box(DIFFICULTY_MEDIUM_X, DIFFICULTY_MEDIUM_Y, DIFFICULTY_MEDIUM_W, DIFFICULTY_MEDIUM_H)) {
            game_settings.difficulty = 2;
            printf("difficulty set to Medium: %d\n", game_settings.difficulty);
        } else if (cursor_inside_box(DIFFICULTY_HARD_X, DIFFICULTY_HARD_Y, DIFFICULTY_HARD_W, DIFFICULTY_HARD_H)) {
            game_settings.difficulty = 3;
            printf("difficulty set to Hard: %d\n", game_settings.difficulty);
        } else if (cursor_inside_box(BACK_TO_MENU_X, BACK_TO_MENU_Y, BACK_TO_MENU_W, BACK_TO_MENU_H)) {
            printf("returning to menu\n");
            // voltar po menu
        }
    }
}
