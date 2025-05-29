#include <lcom/lcf.h>
#include <lcom/lab5.h>
#include <lcom/vbe.h>
#include <lcom/xpm.h>
#include <lcom/utils.h>

#include <stdbool.h>
#include <stdint.h>

#include "projDrivers/video/video.h"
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
    return 0;
}


int(proj_main_loop)(int argc, char* argv[]) {   
    
  //init video mode
  if (vg_init(0x105) == NULL){
    printf("error initializing video mode");
  } // in video.c

  //sub interrupts
  subscribe_interrupts();
  
  //load all xpm to mem - faster rendering
  load_allxpm();

  //draw cursor and click logic

  //init game state
    // load menu state

  //check if cursor clicks on menu buttons
    // if (click on start game)
      // change game state to main game (main loop)
    // if (click on project settings)
      // change game state to project settings
    // if (click on proj rules)
      // change game state to project rules
    // if (click exit)
      // exit

    vg_draw_rectangle(100, 100, 200, 200, 0x01);

    return 0;
}

