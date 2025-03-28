#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>


#include "i8042.h"

int keyboard_hook_id = 0;
bool has_e0 = false;
uint8_t scancode = 0;

void (kbc_ih)() {
    read_byte();
}

int read_byte(){
    uint8_t status;
    uint8_t data;

    sys_inb_count(KBC_STATUS_REG, &status);

    if (status & KBC_OUT_BUF_FULL) {

    if (status & (KBC_PARITY_ERROR | KBC_TIMEOUT_ERROR)) {
        return; 
    }

    sys_inb_count(KBC_OUT_BUF, &data); //*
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
    }
}

int (keyboard_subscribe_int)(uint8_t *bit_no) {
    if (sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &keyboard_hook_id) != OK) {
      printf("Error setting timer interrupt policy\n");
      return -1;
    }
    *bit_no = (uint8_t)keyboard_hook_id;
    return 0;
}
  
int (keyboard_unsubscribe_int)() {
    if (sys_irqrmpolicy(&keyboard_hook_id) != OK) {
        printf("Error removing timer interrupt policy\n");
        return -1;
    }
    return 0;
}