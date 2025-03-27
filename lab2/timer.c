#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

static int timer_hook_id = 0;
unsigned long counter = 0;

/*
FUNCTION DESCRIPTION
  Set the frequency of a specific timer
*/

//int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
//  if (freq < 19 || freq > TIMER_FREQ) //Based on the Intel 8254 PIT freq range limitations
//    return 1; //not a valid freq

//  uint8_t st;
//  if (timer_get_conf(timer , &st) != OK) //save current configuration to avoid data loss
//    return 1; //error fetching current config
  
  /* 
  Structure of the control block from MSB (right) to LSB (left);
  +-----+-----+-----+-----+-----+-----+-----+-----+
  | SC1 | SC0 | RW1 | RW0 | M2  | M1  | M0  | BCD | 
  +-----+-----+-----+-----+-----+-----+-----+-----+
    > SC* Select Counter Bits
    > RW* Initialization Mode
    > M* Timer Count Mode
    > BCD Conting Base

    source: intel-82c54-timer.pdf
  */

  //construct control address to load desired freq onto timer
//  uint8_t ctrl = (st & 0x0F) | TIMER_LSB_MSB | TIMER_SEL(timer);

//  int16_t div = TIMER_FREQ / freq;

//  int8_t div_lsb,div_msb

  //sys_outb caps at 8 bites of information at a time
  //util_get_LSB(div, &lsb); // Get LSB of divisor
  //util_get_MSB(div, &msb); // Get MSB of divisor 

  //if (sys_outb(TIMER_CTRL, control) != OK) 
    //return 1; // Send control word
  //if (sys_outb(TIMER_0 + timer, lsb) != OK) 
    //return 1; // Send LSB
  //if (sys_outb(TIMER_0 + timer, msb) != OK) 
    //return 1; // Send MSB



  //return 0; //success
//}


int (timer_subscribe_int)(uint8_t *bit_no) {
  if (sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &timer_hook_id) != OK) {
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

int timer_get_counter() {
  return counter;
}

void (timer_int_handler)() {
 counter++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
    //error handeling
    if (timer > 2 || st == NULL)
      return 1;


    uint8_t rb_command = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer); // generate a Read Back Command

    //error handeling
    if (sys_outb(TIMER_CTRL, rb_command) != OK)
      return 1;

    return util_sys_inb(TIMER_0 + timer, st);
}


int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) { //Leonor

  /*
  FUNCTION DESCRIPTION
  - conf(uint8_t st) is like a code that describes how the timer is configured
    (uses a union that is already implemented)
  - field is what part of the setup to check aka ...
      * how it starts aka initialization mode or...
      * how it counts (counting mode) or ...
      * if it's using normal or special numbers (BCD flag)
  - the function must take the conf code, decode it according to the field and then print using timer_print_config
    (that's supposed to be implemented by teachers i think)
   */
  uint8_t init_mode_bits = (st >> 4) & 0x03;
  union timer_status_field_val conf_val; //bank for data we need

  /*(TYPES OF FIELDS
      - uint8_t byte;               // The status byte
      - enum timer_init in_mode;    // The initialization mode
      - uint8_t count_mode;         // The counting mode: 0, 1,.., 5
      - bool bcd;
  */
	switch (field) {
        case tsf_all:
            // For tsf_all, pass the entire status byte
            conf_val.byte = st;
            break;

        case tsf_initial:
      //bits 5,4 (as described in part2 of the documentation) describe the initialization mode
      /*
        enum timer_init{
         - INVAL_val, ->00 		//Invalid initialization mode
         - LSB_only, ->01	//Initialization only of the LSB
         - MSB_only, -> 10 //Initialization only of the MSB
         - MSB_after_LSB -> 11	//Initialization of LSB and MSB, in this order
      };
       */


	  	switch (init_mode_bits) {
                case 0:
                    conf_val.in_mode = INVAL_val; // Invalid mode (Duarte: isto ja n fica covered com o default?)
                    break;
                case 1:
                    conf_val.in_mode = LSB_only; // LSB only
                    break;
                case 2:
                    conf_val.in_mode = MSB_only; // MSB only
                    break;
                case 3:
                    conf_val.in_mode = MSB_after_LSB; // LSB followed by MSB
                    break;
                default:
                    conf_val.in_mode = INVAL_val; // Should not happen
                    break;
            }
            break;

   	case tsf_mode:
      // Bits 1-3 of the byte represent the counting mode
      conf_val.count_mode = (st >> 1) & 0x07;
      break;

    case tsf_base:
      conf_val.bcd = st & 0x01;
      break;
    default:
      return 1;
	}
    timer_print_config(timer, field, conf_val);

  	return 0;

}

