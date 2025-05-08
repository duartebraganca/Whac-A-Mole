#include "video_gr.h"
#include <lcom/lcf.h>
#include <lcom/vbe.h>
#include <machine/int86.h>
#include <sys/mman.h>
#include <minix/sysutil.h>

// Global variables to store video mode information
static uint8_t *video_mem;    /* Process (virtual) address to which VRAM is mapped */
uint16_t h_res;        /* Horizontal resolution in pixels */
uint16_t v_res;        /* Vertical resolution in pixels */
static uint8_t bits_per_pixel; /* Number of VRAM bits per pixel */

void *(vg_init)(uint16_t mode) {
    vbe_mode_info_t vmi;
    reg86_t reg86;

    // Get mode information
    if (vbe_get_mode_info(mode, &vmi) != 0) {
        return NULL;
    }

    // Store mode information
    h_res = vmi.XResolution;
    v_res = vmi.YResolution;
    bits_per_pixel = vmi.BitsPerPixel;

    // Map physical memory to process address space FIRST
    int r;
    struct minix_mem_range mr;
    unsigned int vram_base = vmi.PhysBasePtr;
    unsigned int vram_size = h_res * v_res * (bits_per_pixel / 8);

    mr.mr_base = (phys_bytes)vram_base;
    mr.mr_limit = mr.mr_base + vram_size;

    if ((r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)) != 0) {
        return NULL;
    }

    // Map VRAM to process address space
    video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);
    if (video_mem == MAP_FAILED) {
        return NULL;
    }

    // Set up the VBE call AFTER mapping memory
    memset(&reg86, 0, sizeof(reg86));
    reg86.ah = 0x4F;
    reg86.al = 0x02; // VBE function 02 - Set VBE Mode
    reg86.bx = mode | BIT(14); // Set bit 14 to use linear frame buffer, bit 15 is already cleared
    reg86.intno = 0x10; // BIOS video services

    // Call BIOS video service
    if (sys_int86(&reg86) != OK) {
        return NULL;
    }

    return video_mem;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
    // Check if coordinates are within screen bounds
    if (x >= h_res || y >= v_res || x + len > h_res) {
        return 1;
    }

    // Calculate bytes per pixel
    int bytes_per_pixel = bits_per_pixel / 8;
    
    // Calculate starting position in video memory
    uint8_t *ptr = video_mem + (y * h_res + x) * bytes_per_pixel;

    // Draw the line
    for (int i = 0; i < len; i++) {
        // For indexed color mode (8 bits per pixel)
        if (bytes_per_pixel == 1) {
            *ptr = (uint8_t)color;
        }
        // For direct color mode (24 bits per pixel)
        else if (bytes_per_pixel == 3) {
            *ptr = (uint8_t)color;           // Blue
            *(ptr + 1) = (uint8_t)(color >> 8);  // Green
            *(ptr + 2) = (uint8_t)(color >> 16); // Red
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

