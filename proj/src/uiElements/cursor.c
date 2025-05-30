#include "cursor.h"
#include <lcom/lcf.h>
#include "../projDrivers/video/video.h"
#include "../labDrivers/mouse/mouse.h"  
#include "../labDrivers/video/video_gr.h"

#define INITIAL_CURSOR_X 512
#define INITIAL_CURSOR_Y 384
#define X_RES 1024
#define Y_RES 768

//global cursor

cursor _cursor = {0, 0, 0, 0, false, false};

extern uint8_t* hammerCursor_pixmap;
extern xpm_image_t hammerCursor_img;
extern uint8_t* hammerCursorClick_pixmap;
extern xpm_image_t hammerCursorClick_img;

extern unsigned h_res;
extern unsigned v_res;

int cursor_init(void){
     printf("initializing cursor\n");
    _cursor.x = INITIAL_CURSOR_X;
    _cursor.y = INITIAL_CURSOR_Y;
    _cursor.prev_x = INITIAL_CURSOR_X;
    _cursor.prev_y = INITIAL_CURSOR_Y;
    _cursor.click = false;
    _cursor.prev_click = false;
    return 0;
}

int cursor_update_pos(int16_t newX, int16_t newY){
    _cursor.prev_x = _cursor.x;
    _cursor.prev_y = _cursor.y;
    
    _cursor.x = newX;
    _cursor.y = newY;

    return 0;
}

int set_click_state (bool click){
    _cursor.prev_click = _cursor.click;
    _cursor.click = click;
    return 0;
}

void cursor_draw (void) {
    // if cursor in click state, change animation
    if (_cursor.click)
        draw_xpm_transparent(hammerCursorClick_pixmap, &hammerCursorClick_img, _cursor.x, _cursor.y);
    else
        draw_xpm_transparent(hammerCursor_pixmap, &hammerCursor_img, _cursor.x, _cursor.y);
}

void cursor_erase_previous(void) {
    // erase if cursor pos or click state changes
    if (_cursor.prev_x != _cursor.x || _cursor.prev_y != _cursor.y || _cursor.prev_click != _cursor.click) {

        uint16_t w = hammerCursor_img.width;
        uint16_t h = hammerCursor_img.height;
        
        // Use previous click state to get correct dimensions
        if (_cursor.prev_click) {
            w = hammerCursorClick_img.width;
            h = hammerCursorClick_img.height;
        } else {
            w = hammerCursor_img.width;
            h = hammerCursor_img.height;
        }
        
        // Erase by drawing black rectangle at previous position
        vg_draw_rectangle(_cursor.prev_x, _cursor.prev_y, w, h, 0x000000);
    }
}

bool cursor_inside_box(int16_t boxX, int16_t boxY, int16_t boxW, int16_t boxH) {
    return (_cursor.x >= boxX && _cursor.x <= boxX + boxW &&
            _cursor.y >= boxY && _cursor.y <= boxY + boxH);
}

void cursor_handle_movement(int16_t change_in_x, int16_t change_in_y) {
    int16_t new_x = _cursor.x + change_in_x;
    int16_t new_y = _cursor.y - change_in_y;
    
    // check screen bounds
    if (new_x < 0) 
     new_x = 0;
    if ((uint16_t)new_x >= h_res) 
     new_x = (int16_t)(h_res - 1);
    if (new_y < 0) 
     new_y = 0;
    if ((uint16_t)new_y >= v_res) 
     new_y = (int16_t)(v_res - 1);
    
    cursor_update_pos(new_x, new_y);
}

void cursor_handle_packet(struct packet *pp) {
    cursor_handle_movement(pp->delta_x, pp->delta_y);

    set_click_state(pp->lb);

    cursor_erase_previous();

    cursor_draw();
}
