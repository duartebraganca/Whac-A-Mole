#include <lcom/lcf.h>
#include <lcom/timer.h>
#include "timer.h"

unsigned int timer_counter = 0;
static int timer_hook_id = 0;

void (timer_int_handler)(void) {
    timer_counter++;
} 

int (timer_subscribe_int)(uint8_t *bit_no) {
  if (sys_irqsetpolicy(0, IRQ_REENABLE, &timer_hook_id) != OK) {
    printf("Error setting timer interrupt policy\n");
    return -1;
}
*bit_no = (uint8_t)timer_hook_id;
return 0;
}

int (timer_unsubscribe_int)() {
  if (sys_irqrmpolicy(&timer_hook_id) != OK) {
      printf("Error removing timer interrupt policy\n");
      return -1;
  }

  return 0;
}
