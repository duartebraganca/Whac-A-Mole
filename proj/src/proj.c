#include <lcom/lcf.h>
#include <lcom/lab5.h>
#include <lcom/vbe.h>
#include <lcom/xpm.h>
#include <lcom/utils.h>

#include <stdbool.h>
#include <stdint.h>

#include "labDrivers/video/video_gr.h"
#include "labDrivers/mouse/mouse.h"
#include "labDrivers/keyboard/keyboard.h"
#include "labDrivers/keyboard/kbc.h"
#include "labDrivers/keyboard/i8042.h"
#include "projDrivers/timer/i8254.h"
#include "utils/utils.h"


extern unsigned int timer_counter;


int main(int argc, char *argv[]) {
  // general settings
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/proj/trace.txt");
  lcf_log_output("/home/lcom/labs/proj/output.txt");
  if (lcf_start(argc, argv))
    return 1;
  lcf_cleanup();
  
  //sub drivers
  if (subscribe_interrupts() != 0){ // in utils.c
   printf("error subscribing drivers");
   return 1;
  }
  
  //init cursor

  //init game state

  //load menuxpm

  //switch case buttons to change game states

  return 0;
}


int(proj_main_loop)(int argc, char* argv[]) {   
    vg_init(0x105);
    vg_draw_rectangle(100, 100, 200, 200, 0x01);
    load_allxpm();
    subscribe_interrupts();

    return 0;
}

