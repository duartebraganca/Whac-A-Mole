#ifndef SETTINGS_H
#define SETTINGS_H

void settings_menu();
void draw_sensitivity_slider(int sensitivity);
void handle_slider_input(int new_sensitivity);

extern int mouse_sensitivity;

#endif // SETTINGS_H