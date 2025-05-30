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

cursor _cursor = {0, 0, false};

int cursor_init(void){
     printf("initializing cursor\n");
    _cursor.x = INITIAL_CURSOR_X;
    _cursor.y = INITIAL_CURSOR_Y;
    _cursor.click = false;
    return 0;
}

int cursor_update_pos(int16_t newX, int16_t newY){
    printf ("updating cursor pos");

    _cursor.x = newX;
    _cursor.y = newY;

    draw_cursor(_cursor.x, _cursor.y);
    return 0;
}

int set_click_state (bool click){
    printf ("updating click state in cursor");
    _cursor.click = click;
    return 0;
}

bool cursor_inside_box(int16_t boxX, int16_t boxY, int16_t boxW, int16_t boxH) {
    printf ("checking if cursor inside box");
    return (_cursor.x >= boxX && _cursor.x <= boxX + boxW &&
            _cursor.y >= boxY && _cursor.y <= boxY + boxH);
}

void cursor_handle_packet(struct packet *pp) {
    int16_t new_x = _cursor.x + pp->delta_x;
    int16_t new_y = _cursor.y - pp->delta_y;
    
    // check bounds
    if (new_x < 0) new_x = 0;
    if (new_x > X_RES-1) new_x = X_RES-1;
    if (new_y < 0) new_y = 0;
    if (new_y > Y_RES-1) new_y = Y_RES-1;
    
    cursor_update_pos(new_x, new_y);
    
    // handle mouse click
    set_click_state(pp->lb);
}

// TODO:

// MIGRATE THE LOGIC IN PROJ.C OF THE CURSOR IN HERE (DRAWING ETC)

// IMPLEMENT A FUNCTION THAT CHECKS IF THE CURSOR IS BEING CLICKED AND CHANGES DEFAULT SPRITE (hammerCursor.xpm to hammerCursorClick.xpm)
