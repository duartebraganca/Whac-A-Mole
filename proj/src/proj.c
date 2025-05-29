#include <lcom/lcf.h>
#include <lcom/lab5.h>
#include <lcom/vbe.h>
#include <lcom/xpm.h>
#include <lcom/utils.h>

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "deviceDrivers/video/video_gr.h"
#include "deviceDrivers/mouse/mouse.h"
#include "deviceDrivers/keyboard/keyboard.h"
#include "deviceDrivers/keyboard/kbc.h"
#include "deviceDrivers/keyboard/i8042.h"
#include "deviceDrivers/timer/i8254.h"


extern unsigned int timer_counter;
extern unsigned h_res;
extern unsigned v_res;
extern unsigned bits_per_pixel;
extern uint8_t* secondary_buffer;

extern uint8_t* cursor_pixmap;
extern xpm_image_t cursor_img;
extern uint8_t* quit_button_pixmap;
extern xpm_image_t quit_button_img;
extern uint8_t* mole_icon_pixmap;
extern xpm_image_t mole_icon_img;


int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/proj/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/proj/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int subscribe_interrupts(){
    if (mouse_send_cmd_with_ack(MOUSE_ENABLE_DATA_REPORT) != 0) return 1;

    uint8_t mouse_bit_no, timer_bit_no, keyboard_bit_no;
    int mouse_rq, timer_rq, keyboard_rq;

    if (mouse_subscribe(&mouse_bit_no) != 0) return 1;
    if (keyboard_subscribe_int(&keyboard_bit_no) != 0) return 1;
    if (timer_subscribe_int(&timer_bit_no) != 0) return 1;

    mouse_rq = BIT(mouse_bit_no);
    keyboard_rq = BIT(keyboard_bit_no);
    timer_rq = BIT(timer_bit_no);

    bool temp = true;

    uint8_t packet_bytes[3];
    uint8_t byte_idx = 0;
    int16_t x = (int16_t)(h_res/2), y = (int16_t)(v_res/2);  // Start cursor in center of screen
    int16_t prev_x = x, prev_y = y;    
    
    draw_cursor(x,y); // Draw initial cursor
    drawImage(quit_button_pixmap, &quit_button_img, 500, 500);
    drawImage(mole_icon_pixmap, &mole_icon_img, 200, 200); 
    drawImage(quit_button_pixmap, &quit_button_img, 500, 500);

    int ipc_status, r;
    message msg;
    while(temp){
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d\n", r);
            continue;
        }
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & timer_rq) {
                        timer_int_handler();
                        if (timer_counter >= 60 * sys_hz()) { // check for x seconds inactivity
                            printf("10 seconds passed\n");
                            temp = false;
                        }
                    }

                    if (msg.m_notify.interrupts & mouse_rq) {
                        mouse_ih();
                        if (mouse_error) break;
                        uint8_t b = mouse_byte;
                        if (byte_idx == 0 && !(b & BIT(3))) break; 
                        packet_bytes[byte_idx++] = b;
                        if (byte_idx == 3) {
                            struct packet pp;
                            process_packet(&pp, packet_bytes);
                            


                            prev_x = x;
                            prev_y = y;
                            
                            x += pp.delta_x;
                            y -= pp.delta_y;  
                            
                            // screen bounds
                            if (x < 0) x = 0;
                            if ((uint16_t)x >= h_res) x = (int16_t)(h_res - 1);
                            if (y < 0) y = 0;
                            if ((uint16_t)y >= v_res) y = (int16_t)(v_res - 1);
                        
                            drawImage(mole_icon_pixmap, &mole_icon_img, 200, 200);
                            drawImage(quit_button_pixmap, &quit_button_img, 500, 500);
                            
                            draw_cursor(x,y); 
                            // left click is inside rectangle
                            if (pp.lb && !pp.rb && !pp.mb) { 
                                if (x >= 100 && x <= 300 && y >= 100 && y <= 300) {
                                    printf("Left click detected inside rectangle!\n");
                                }
                            }
                            
                            byte_idx = 0;
                        }
                    
                    }

                    if (msg.m_notify.interrupts & keyboard_rq) {
                        kbc_ih();
                        if (scancode == 0x81) { 
                            temp=false;
                        }
                    }
                    break;
                default:
                    break;
            }
        }
    }
    // attetion to ther order of mouse mught break
    free_allxpm();
    if(mouse_send_cmd_with_ack(MOUSE_DISABLE_DATA_REPORT)!=0) return 1;
    if(mouse_unsubscribe()!=0) return 1;
    if(keyboard_unsubscribe_int()!=0) return 1;
    if(timer_unsubscribe_int()!=0) return 1;
    if (vg_exit() != 0) return 1;
    return 0;
}

int(proj_main_loop)(int argc, char* argv[]) {   
    vg_init(0x118);
    vg_draw_rectangle(100, 100, 200, 200, 0xFFFFFFFF);
    load_allxpm();
    subscribe_interrupts();

    return 0;
}

