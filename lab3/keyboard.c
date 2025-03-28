#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>


#include "i8042.h"

//scancode and has_e0 needs global

void (kbc_ih)() {
    uint8_t status;
    uint8_t data;
    static bool has_e0 = false;

    sys_inb_count(KBC_STATUS_REG, &status);

    if (status & KBC_OUT_BUF_FULL) {

    if (status & (KBC_PARITY_ERROR | KBC_TIMEOUT_ERROR)) {
        return; 
    }

    sys_inb_count(KBC_OUT_BUF, &data);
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
    //sys_inb_counter++; pq?
    }
}