#include "proj.h"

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


int (proj_main_loop)(int argc, char* argv[]) {   
    
  //init video mode
  if (vg_init(0x105) == NULL){
    printf("error initializing video mode");
    return 1;
  } // in video.c

  //sub interrupts
  subscribe_interrupts();
  
  //load all xpm to mem - faster rendering
  load_allxpm();

  //init game state in menu
  game game_ = {MENU_STATE, true};

  // load menu state
  load(game_.currState);

  while (game_.running){
    //check if cursor clicks on menu buttons
    switch (game_.currState){
      case MENU_STATE:
        handle_menu_input(&game_);
        load (MENU_STATE);
        break;
      case MAIN_GAME_STATE:
        handle_game_input(&game_);
        load (MAIN_GAME_STATE);
        break;
      case SETTINGS_STATE:
        handle_settings_input(&game_);  
        load (SETTINGS_STATE);
        break;
      case RULES_STATE:
        handle_rules_input(&game_);
        load (RULES_STATE);
        break;
      case EXIT_STATE:
        game_.running = false;
        break;
    }
  }

  return 0;
}

