#include "settings.h"
#include "uiElements/cursor.h"
#include "projDrivers/video/video.h"


// variavel settings, sensibilidade 1 e dificuldade 1: easy
Settings game_settings = {1.0, 1};

uint8_t* settings_screen_pixmap;
xpm_image_t settings_screen_img;
uint8_t* selector_pixmap;
xpm_image_t selector_img;

void draw_settings_menu() {
    vg_draw_rectangle(0, 0, h_res, v_res, 0xFFFFFF); // background

    drawImage(settings_screen_pixmap, &settings_screen_img, 0, 0); 
}
