#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "i8042.h"

//como fazer sys_inb_counter global?

int sys_inb_count(port_t port, uint32_t *byte) {
    sys_inb_counter++; 
    return sys_inb(port, byte);
}
