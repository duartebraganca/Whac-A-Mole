#include <lcom/lcf.h>
#include <lcom/timer.h>
#include "timer.h"
#include "i8042.h"

unsigned int timer_counter = 0;
static int timer_hook_id = 0;

void (timer_int_handler)(void) {
    timer_counter++;
} 

int (timer_subscribe_int)(uint8_t *bit_no) {
  if (sys_irqsetpolicy(IRQ0_TIMER, IRQ_REENABLE, &timer_hook_id) != OK) {
    printf("Error setting timer interrupt policy\n");
    return -1;
}
*bit_no = IRQ0_TIMER;
return 0;
}

int (timer_unsubscribe_int)() {
  if (sys_irqrmpolicy(&timer_hook_id) != OK) {
      printf("Error removing timer interrupt policy\n");
      return -1;
  }

  return 0;
}
