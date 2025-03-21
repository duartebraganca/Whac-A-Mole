#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "i8042.h"

int sys_inb_count(port_t port, uint32_t *byte) {
    sys_inb_counter++; 
    return sys_inb(port, byte);
}

void (kbc_ih)() {
  uint8_t status;
  uint8_t data;

    sys_inb_count(KBC_STATUS_REG, &status);

  if (status & KBC_OUT_BUF_FULL) {
    
    if (status & (KBC_PARITY_ERROR | KBC_TIMEOUT_ERROR)) {
        return; 
    }
    
    sys_inb_count(KBC_OUT_BUF, &data);

    scancode = data;
    sys_inb_counter++;
  }

  //acho que falta dar handle de scancodes com 2 bytes
}