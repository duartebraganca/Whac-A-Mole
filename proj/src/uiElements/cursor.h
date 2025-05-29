#ifndef _CURSOR_H_
#define _CURSOR_H_

#include <stdint.h>
#include <stdbool.h>
struct packet; //need to 

typedef struct 
{
    int16_t x;
    int16_t y;
    bool click;
} cursor;

// global cursor
extern cursor _cursor;

int cursor_init(void);
int cursor_update_pos(int16_t newX, int16_t newY);
int set_click_state(bool click);
void draw_cursor(int16_t x, int16_t y); 
void erase_cursor(int16_t x, int16_t y);   
bool cursor_inside_box(int16_t boxX, int16_t boxY, int16_t boxW, int16_t boxH);
void cursor_handle_packet(struct packet *pp);

#endif
