#include <lcom/lcf.h>

#include <lcom/lab3.h>


#include <stdbool.h>
#include <stdint.h>


#include "i8042.h"
bool has_e0 = false;
uint8_t scancode = 0;
int sys_inb_counter = 0;

int read_byte() {
    uint8_t status = 0;
    uint8_t data = 0;
    uint32_t status_32, data_32;
    sys_inb_counter++;
    sys_inb(KBC_STATUS_REG, &status_32);

    status = (uint8_t) status_32; // Convert 32-bit to 8-bit

    if (status & KBC_OUT_BUF_FULL) {
        if (status & (KBC_PARITY_ERROR | KBC_TIMEOUT_ERROR)) {
            return 1; 
        }

        sys_inb(KBC_OUT_BUF, &data_32);
        data = (uint8_t) data_32; // Convert 32-bit to 8-bit

        if (data == 0xE0) { 
            has_e0 = true; 
            return 0; 
        }
        if (has_e0) { 
            scancode = (0xE0 << 8) | data; 
            has_e0 = false;
        } else {
            scancode = data; 
        }
        sys_inb_counter++;
    }
    return 0;
}


void (kbc_ih)() {
    read_byte();
}
/*
int(keyboard_subscribe_int)(uint8_t *bit_no) {
    int policy = IRQ_REENABLE | IRQ_EXCLUSIVE;
    if (sys_irqsetpolicy(1, policy, &keyboard_hook_id) != OK) {
      printf("Error setting timer interrupt policy\n");
      return -1;
    }
    *bit_no = (uint8_t)keyboard_hook_id;
    return 0;
}

int(keyboard_unsubscribe_int)() {
  if (sys_irqrmpolicy(&keyboard_hook_id) != OK) {
    printf("Error removing timer interrupt policy\n");
    return -1;
  }
    return 0;
}
*/
