#include "cursor.h"
#include <lcom/lcf.h>
#include "../projDrivers/video/video.h"
#include "../labDrivers/mouse/mouse.h"  

//global cursor

cursor _cursor;

int cursor_init(void){
    printf ("drawing cursor");
}

int cursor_update_pos(int16_t newX, int16_t newY){
    printf ("updating cursor pos");
}
int set_click_state (bool click){
    printf ("updating click state in cursor")
}
void draw_cursor (void) {
    printf ("drawing cursor")
}
void erase_cursor (void) {
    printf ("erasing cursor")
}

bool cursor_inside_box (int16_t boxX, int16_t boxY) {
    printf ("checking if cursor inside box")
}