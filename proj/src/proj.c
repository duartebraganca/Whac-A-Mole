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
    
  // init video mode
  if (vg_init(0x118) == NULL){
    printf("error initializing video mode");
    return 1;
  }

  // sub interrupts
  uint8_t mouse_bit_no, timer_bit_no, keyboard_bit_no;
    
  if (subscribe_interrupts(&mouse_bit_no, &timer_bit_no, &keyboard_bit_no) != 0) {
      printf("error subbing\n");
      vg_exit();
      return 1;
  }
  
  int mouse_rq = BIT(mouse_bit_no);
  int keyboard_rq = BIT(keyboard_bit_no);
  int timer_rq = BIT(timer_bit_no);

  // load all xpm to mem - faster rendering
  load_allxpm();

  cursor_init();
  // INIT MOLES

  game game_ = {MENU_STATE, true};

  load(game_.currState);

  cursor_save_background();
  cursor_draw();

  // mouse packet variables 
  uint8_t packet_bytes[3];
  uint8_t byte_idx = 0;

  int ipc_status, r;
  message msg;
  bool screen_needs_redraw = false;

  while (game_.running){
    //-------------------------
    // INTERRUPT LOGIC 
    //-------------------------
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d\n", r);
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
        switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE:
                // Mouse interrupt
                if (msg.m_notify.interrupts & mouse_rq) {
                 mouse_ih();
                 if (mouse_error) break;
    
                 uint8_t b = mouse_byte;
                 if (byte_idx == 0 && !(b & BIT(3))) break; 
    
                 packet_bytes[byte_idx++] = b;
                 if (byte_idx == 3) {
                  struct packet pp;
                  process_packet(&pp, packet_bytes);
                  // Handle cursor movement and clicking
                  cursor_handle_packet(&pp);
                  byte_idx = 0;
                }
               }
                // Keyboard interrupt
                if (msg.m_notify.interrupts & keyboard_rq) {
                    kbc_ih();
                    if (scancode == 0x81) { // ESC key released
                        game_.running = false;
                    }
                }

                // timer interrupt 
                if (msg.m_notify.interrupts & timer_rq) {
                    timer_int_handler(); // Your timer handler
                    
                    // Update game logic on timer interrupts
                    if (game_.currState == MAIN_GAME_STATE) {
                        moles_update();
                        // Redraw moles
                        moles_draw();
                        cursor_save_background();
                        cursor_draw();
                    }
                    // TODO IMPLEMENT TIME LIMIT (#define TIME_LIMIT 300)
                }
                break;
            default:
                break;
        }
    }
    
    //-------------------------
    // GAME LOGIC
    //-------------------------
    gameState prev_state = game_.currState;
    
    switch (game_.currState){
      case MENU_STATE:
        handle_menu_input(&game_);
        if (prev_state != game_.currState) {
            screen_needs_redraw = true;
        }
        break;
      case MAIN_GAME_STATE:
        handle_game_input(&game_);
        if (prev_state != game_.currState) {
            screen_needs_redraw = true;
        }
        break;
      case SETTINGS_STATE:
        handle_settings_input(&game_);
        if (prev_state != game_.currState) {
            screen_needs_redraw = true;
        }
        break;
      // case RULES_STATE:
      //   handle_rules_input(&game_);
      //   if (prev_state != game_.currState) {
      //       screen_needs_redraw = true;
      //   }
      // break;
      case EXIT_STATE:
        game_.running = false;
        break;
    }
    
    if (screen_needs_redraw) {
        load(game_.currState);
        cursor_save_background();
        cursor_draw();
        screen_needs_redraw = false;
    }
  }

  // cleanup
  cursor_cleanup();
  free_allxpm();
  unsubscribe_interrupts();
  vg_exit();
  return 0;
}

