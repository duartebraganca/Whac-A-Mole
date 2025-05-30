#include "settings.h"
#include "uiElements/cursor.h"
#include "projDrivers/video/video.h"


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
