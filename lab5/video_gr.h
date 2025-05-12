#ifndef _VIDEO_GR_H_
#define _VIDEO_GR_H_

#include <lcom/lcf.h>
#include <lcom/vbe.h>
#include <lcom/xpm.h>
#include <machine/int86.h>
#include <sys/mman.h>
#include <minix/sysutil.h>

// External variables
extern uint16_t h_res;        /* Horizontal resolution in pixels */
extern uint16_t v_res;        /* Vertical resolution in pixels */

// Function declarations
void *(vg_init)(uint16_t mode);
int (vg_exit)(void);
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
int (vg_set_pixel)(uint16_t x, uint16_t y, uint32_t color);
#endif 
