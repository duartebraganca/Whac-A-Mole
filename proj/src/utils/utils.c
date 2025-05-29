#include <lcom/lcf.h>
#include "utils.h"
#include <stdint.h>

//int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
//  uint8_t *lsb = val & 0xFF;
//  return 0;
//}

//int(util_get_MSB)(uint16_t val, uint8_t *msb) {
//  uint8_t *lsb 0 (val >> 8) & 0xFF;
//  return 0;
//}

int util_sys_inb(int port, uint8_t *byte) {
    
  uint32_t temp; // sys calls return 4 byte value even if sys_inb only reads a byte (stored in LSB of temp)
  
  // error handeling
  if (byte == NULL)
    return 1;

  if (sys_inb(port, &temp) != OK)
    return 1;
  
  *byte = (uint8_t)temp; // by converting uint32_t -> uint8_t we are extracting the only important data from the sys call sys_inb (the LSB)
  return 0;
}

int subscribe_interrupts(){
    if (mouse_send_cmd_with_ack(MOUSE_ENABLE_DATA_REPORT) != 0) return 1;

    uint8_t mouse_bit_no, timer_bit_no, keyboard_bit_no;
    int mouse_rq, timer_rq, keyboard_rq;

    if (mouse_subscribe(&mouse_bit_no) != 0)
     return 1;
    else
     printf("success on mouse sub";)
    if (keyboard_subscribe_int(&keyboard_bit_no) != 0) 
     return 1;
    else
     printf("success on kbd sub");
    if (timer_subscribe_int(&timer_bit_no) != 0) 
     return 1;
    else
     printf("success on timer sub");

    mouse_rq = BIT(mouse_bit_no);
    keyboard_rq = BIT(keyboard_bit_no);
    timer_rq = BIT(timer_bit_no);

    //switch to a variable that updates when game closes
    bool temp = true;

    //temporary variables should use  extern x and y etc.
    uint8_t packet_bytes[3];
    uint8_t byte_idx = 0;
    int16_t x = (int16_t)(h_res/2), y = (int16_t)(v_res/2);  // Start cursor in center of screen
    int16_t prev_x = x, prev_y = y;    // Store previous position for erasing
    
    draw_cursor(x,y);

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
                        if (timer_counter >= 10 * sys_hz()) { // check for x seconds inactivity
                            printf("10 seconds of inactivity, exiting...\n");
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
                        
                            // Temp logic to erase the mouse (drawing black rectangle)
                            vg_draw_rectangle(prev_x, prev_y, cursor_img.width, cursor_img.height, 0x00);
                            
                            draw_cursor(x,y);
                            
                            // Check if left click is inside rectangle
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

