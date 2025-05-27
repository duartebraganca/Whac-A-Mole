#include "settings.h"
#include <stdio.h>

// default mouse sensitivity
int mouse_sensitivity = 1;

void draw_sensitivity_slider(int sensitivity) {
    printf("Mouse Sensitivity: %dx\n", sensitivity);
    // desenhar slider aqui
}

void handle_slider_input(int new_sensitivity) {
    // Update sensitivity level
    mouse_sensitivity = new_sensitivity;
    printf("Updated Mouse Sensitivity to %dx\n", mouse_sensitivity);
}

void settings_menu() {
    int sensitivity = mouse_sensitivity;

    // desenha settings
    printf("Settings Menu\n");
    draw_sensitivity_slider(sensitivity);

    int new_sensitivity = get_user_input(); 
    if (new_sensitivity >= 1 && new_sensitivity <= 5) {
        handle_slider_input(new_sensitivity);
    }
}
