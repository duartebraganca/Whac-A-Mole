#ifndef _VIDEO_GR_H_
#define _VIDEO_GR_H_

#include <lcom/lcf.h>
#include <lcom/vbe.h>
#include <lcom/xpm.h>
#include <machine/int86.h>
#include <sys/mman.h>
#include <minix/sysutil.h>

// global variables
extern unsigned h_res;     
extern unsigned v_res;        
extern vbe_mode_info_t vmi; 

// Function prototypes
void *(vg_init)(uint16_t mode);
int (vg_exit)(void);
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
int (vg_set_palette_entry)(uint8_t index, uint32_t color);
int (vg_read_pixel)(uint16_t x, uint16_t y, uint32_t *color);
void (draw_cursor)(int16_t x, int16_t y);
void (erase_cursor)(int16_t x, int16_t y);
#endif 
