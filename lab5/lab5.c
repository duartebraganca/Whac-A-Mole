// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

// Any header files included below this line should have been created by you

#include "video_gr.h"
#include "keyboard.h"

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab5/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

extern uint16_t h_res;
extern uint16_t v_res;

int(video_test_init)(uint16_t mode, uint8_t delay) {
  // Initialize video mode
  if (vg_init(mode) == NULL) {
    return 1; // Return error if initialization fails
  }

  // Wait for specified delay
  sleep(delay);

  // Return to text mode
  if (vg_exit() != 0) {
    return 1; // Return error if exit fails
  }

  return 0; // Success
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y,
                          uint16_t width, uint16_t height, uint32_t color) {
    // Initialize video mode
    if (vg_init(mode) == NULL) {
        return 1;
    }

    // Draw the rectangle by drawing horizontal lines
    for (int i = 0; i < height; i++) {
        if (vg_draw_hline(x, y + i, width, color) != 0) {
            return 1;
        }
    }

    // Subscribe to keyboard interrupts
    uint8_t bit_no = 1;
    int kbd_irq = BIT(bit_no);
    if (keyboard_subscribe_int(&bit_no) != 0) {
        return 1;
    }

    // Wait for ESC key
    int ipc_status;
    message msg;
    while (1) {
        if (driver_receive(ANY, &msg, &ipc_status) != 0) {
            continue;
        }
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & kbd_irq) {
                        kbc_ih();
                        if (scancode == 0x81) { // ESC key break code
                            // Unsubscribe from keyboard interrupts
                            if (keyboard_unsubscribe_int() != 0) {
                                return 1;
                            }
                            // Return to text mode
                            if (vg_exit() != 0) {
                                return 1;
                            }
                            return 0;
                        }
                    }
                    break;
                default:
                    break;
            }
        }
    }
}

int(video_test_pattern)(uint16_t mode, uint8_t no_rectangles, uint32_t first, uint8_t step) {
    // Initialize video mode
    if (vg_init(mode) == NULL) {
        return 1;
    }

    // Get mode information
    vbe_mode_info_t vmi;
    if (vbe_get_mode_info(mode, &vmi) != 0) {
        vg_exit();
        return 1;
    }

    // Calculate rectangle dimensions
    uint16_t rect_width = h_res / no_rectangles;
    uint16_t rect_height = v_res / no_rectangles;

    // Draw the pattern
    for (int row = 0; row < no_rectangles; row++) {
        for (int col = 0; col < no_rectangles; col++) {
            uint32_t color;
            
            if (vmi.MemoryModel == 0x04) { // Indexed color mode
                // Calculate color index using the exact formula
                color = (first + (row * no_rectangles + col) * step) % (1 << vmi.BitsPerPixel);
            } else { // Direct color mode
              // Extract RGB components from first color
                uint8_t r_first = (first >> vmi.RedFieldPosition) & ((1 << vmi.RedMaskSize) - 1);
                uint8_t g_first = (first >> vmi.GreenFieldPosition) & ((1 << vmi.GreenMaskSize) - 1);
                uint8_t b_first = (first >> vmi.BlueFieldPosition) & ((1 << vmi.BlueMaskSize) - 1);

                // Calculate RGB components using the exact formulas
                uint8_t r = (r_first + col * step) % (1 << vmi.RedMaskSize);
                uint8_t g = (g_first + row * step) % (1 << vmi.GreenMaskSize);
                uint8_t b = (b_first + (col + row) * step) % (1 << vmi.BlueMaskSize);

                // Combine RGB components into color
                color = (r << vmi.RedFieldPosition) | 
                       (g << vmi.GreenFieldPosition) | 
                       (b << vmi.BlueFieldPosition);
            }

            // Draw the rectangle
            if (vg_draw_rectangle(col * rect_width, row * rect_height, rect_width, rect_height, color) != 0) {
                vg_exit();
                return 1;
            }
        }
    }

    // Draw black stripes if needed
    // Right stripe
    if (h_res % no_rectangles != 0) {
        uint16_t stripe_width = h_res - (no_rectangles * rect_width);
        if (vg_draw_rectangle(no_rectangles * rect_width, 0, stripe_width, v_res, 0) != 0) {
            vg_exit();
            return 1;
        }
    }

    // Bottom stripe
    if (v_res % no_rectangles != 0) {
        uint16_t stripe_height = v_res - (no_rectangles * rect_height);
        if (vg_draw_rectangle(0, no_rectangles * rect_height, h_res, stripe_height, 0) != 0) {
            vg_exit();
            return 1;
        }
    }

    // Subscribe to keyboard interrupts
    uint8_t bit_no = 1;
    int kbd_irq = BIT(bit_no);
    if (keyboard_subscribe_int(&bit_no) != 0) {
        vg_exit();
        return 1;
    }

    // Wait for ESC key
    int ipc_status;
    message msg;
    while (1) {
        if (driver_receive(ANY, &msg, &ipc_status) != 0) {
            continue;
        }
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & kbd_irq) {
                        kbc_ih();
                        if (scancode == 0x81) { // ESC key break code
                            // Unsubscribe from keyboard interrupts
                            if (keyboard_unsubscribe_int() != 0) {
                                vg_exit();
                                return 1;
                            }
                            // Return to text mode
                            if (vg_exit() != 0) {
                                return 1;
                            }
                            return 0;
                        }
                    }
                    break;
                default:
                    break;
            }
        }
    }
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
  /* To be completed */
  printf("%s(%8p, %u, %u): under construction\n", __func__, xpm, x, y);

  return 1;
}

int(video_test_move)(xpm_map_t xpm, uint16_t xi, uint16_t yi, uint16_t xf, uint16_t yf,
                     int16_t speed, uint8_t fr_rate) {

    uint8_t timer_irq, kbc_irq;

    if (timer_subscribe_int(&timer_irq)!= 0) {
        return 1;
    }

    if (keyboard_subscribe_int(&irq_set_keyboard) != 0) {
        return 1;
    }

    if (vg_init(INDEXED_COLOR) == NULL) {
        return 1;
    }

    xpm_image_t img;
    uint8_t *sprite_data = xpm_load(xpm, XPM_INDEXED, &img);

    Sprite *sprite = create_sprite(sprite_data, img.width, img.height, xi, yi, 0, 0);

    bool horizontal = (yi == yf), vertical = (xi == xf);
        //either horizontal or vertical movement
        if (!horizontal && !vertical) {
            vg_exit();
            destroy_sprite(sprite);
            return 1;
        }

    int remaining_steps = horizontal ? abs(xf - xi) : abs(yf - yi);
    int frame_interval = sys_hz() / fr_rate;
    int frame_tick = 0;

    int dx = 0, dy = 0;
    if (horizontal) dx = (xf > xi) ? 1 : -1;
    if (vertical) dy = (yf > yi) ? 1 : -1;

    if (speed > 0) {
        dx *= speed;
        dy *= speed;
    }

    draw_sprite(sprite);

  int ipc_status;
  message msg;

  while (scancode != ESC_BREAK_CODE) {
    int r = driver_receive(ANY, &msg, &ipc_status);
    if (r != 0) continue;

    if (is_ipc_notify(ipc_status)) {
        switch (_ENDPOINT_P(msg.m_source)) {

        case HARDWARE:
            if (msg.m_notify.interrupts & BIT(timer_irq)) {
                timer_int_handler();
            if (speed > 0) {
                if (global_interrupt_counter % frame_interval == 0 && remaining_steps > 0) {
                    clear_sprite(sprite);
                    move_sprite(sprite, dx, dy);
                    draw_sprite(sprite);
                    remaining_steps -= speed;
                if (remaining_steps < 0) remaining_steps = 0;
                }
            } else {
                if (++frame_tick >= abs(speed) && remaining_steps > 0) {
                    frame_tick = 0;
                    clear_sprite(sprite);
                    move_sprite(sprite, dx / abs(dx), dy / abs(dy));
                    draw_sprite(sprite);
                    remaining_steps--;
                }
            }
            }

            if (msg.m_notify.interrupts & BIT(kbd_irq)) {
                kbc_ih();
            if (status_error) return 1;
            }

            break;
        }
    }
    }

    destroy_sprite(sprite);
    keyboard_unsubscribe_int();
    timer_unsubscribe_int();
    vg_exit();

    return 0;
}

