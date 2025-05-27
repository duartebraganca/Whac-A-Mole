#include "video_gr.h"
#include <lcom/lcf.h>
#include <lcom/vbe.h>
#include <machine/int86.h>
#include <sys/mman.h>
#include <minix/sysutil.h>


static uint8_t *video_mem;   
unsigned h_res;       
unsigned v_res;        
static unsigned bits_per_pixel; 
vbe_mode_info_t vmi;

void *(vg_init)(uint16_t mode) {

    reg86_t reg86;

    if (vbe_get_mode_info(mode, &vmi) != 0) {
        return NULL;
    }

    h_res = vmi.XResolution;
    v_res = vmi.YResolution;
    bits_per_pixel = vmi.BitsPerPixel;

    // Allocating space for vram
    int r;
    struct minix_mem_range mr;
    unsigned int vram_base = vmi.PhysBasePtr;
    unsigned int vram_size = h_res * v_res * (bits_per_pixel / 8);

    mr.mr_base = (phys_bytes)vram_base;
    mr.mr_limit = mr.mr_base + vram_size;

    if ((r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)) != 0) {
        return NULL;
    }

    // Map VRAM allocated space
    video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);
    if (video_mem == MAP_FAILED) {
        return NULL;
    }

    memset(&reg86, 0, sizeof(reg86));
    reg86.ah = 0x4F;
    reg86.al = 0x02; 
    reg86.bx = mode | BIT(14); 
    reg86.intno = 0x10; 

    if (sys_int86(&reg86) != OK) {
        return NULL;
    }

    return video_mem;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
    if (x >= h_res || y >= v_res || x + len > h_res) {return 1;}

    int bytes_per_pixel = bits_per_pixel / 8;
    
    uint8_t *ptr = video_mem + (y * h_res + x) * bytes_per_pixel;

    for (int i = 0; i < len; i++) {
        switch (bytes_per_pixel) {
            case 1: // 8 bit 
                *ptr = (uint8_t)color;
                break;

            case 2: // 15/16 bit
                if (vmi.MemoryModel == 0x06) { 
                    uint16_t color15 = ((color & 0x1F) << 10) |     
                                     ((color & 0x1F00) >> 3) |    
                                     ((color & 0x1F0000) >> 16);   
                    *(uint16_t *)ptr = color15;
                } else { // 16 bit 
                    uint16_t color16 = ((color & 0x1F) << 11) |      
                                     ((color & 0x3F00) >> 2) |     
                                     ((color & 0x1F0000) >> 16);   
                    *(uint16_t *)ptr = color16;
                }
                break;

            case 3: // 24 bit
                *ptr = (uint8_t)color;           
                *(ptr + 1) = (uint8_t)(color >> 8);  
                *(ptr + 2) = (uint8_t)(color >> 16); 
                break;

            case 4: // 32 bit
                *(uint32_t *)ptr = color;
                break;
        }
        ptr += bytes_per_pixel;
    }

    return 0;
}

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    // Draw the rectangle by drawing horizontal lines
    for (int i = 0; i < height; i++) {
        if (vg_draw_hline(x, y + i, width, color) != 0) {
            return 1;
        }
    }
    return 0;
}

