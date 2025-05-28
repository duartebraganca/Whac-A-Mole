#include <lcom/lcf.h>
#include <lcom/lab5.h>
#include <lcom/vbe.h>
#include <lcom/xpm.h>

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "../headers/i8042.h"
#include "../headers/video_gr.h"
#include "../headers/keyboard.h"
#include "../headers/mouse.h"
#include "../headers/timer.h"

int main(int argc, char *argv[]) {
  // default settings
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/proj/trace.txt");
  lcf_log_output("/home/lcom/labs/proj/output.txt");
  if (lcf_start(argc, argv))
    return 1;

  // main loop
  int exit_status = proj_main_loop(argc,argv);

  lcf_cleanup();
  return exit_status;
}

int(proj_main_loop)(int argc, char* argv[]) {
    int exit_status = video_test_rectangle(0x105,100, 100, 200, 200, 0x01); 
    return exit_status;
} 
