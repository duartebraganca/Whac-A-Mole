#ifndef _SETTINGS_H_
#define _SETTINGS_H_

void settings_menu();
void draw_sensitivity_slider(int sensitivity);
void handle_slider_input(int new_sensitivity);

extern int mouse_sensitivity;

#endif 
