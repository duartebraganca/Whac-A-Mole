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
  if (vg_init(0x118) == NULL){
    printf("error initializing video mode");
    return 1;
  } // in video.c

  //sub interrupts
  uint8_t mouse_bit_no, timer_bit_no, keyboard_bit_no;
    
  if (subscribe_interrupts(&mouse_bit_no, &timer_bit_no, &keyboard_bit_no) != 0) {
      printf("error subbing\n");
      vg_exit();
      return 1;
  }
  
  int mouse_rq = BIT(mouse_bit_no);
  int keyboard_rq = BIT(keyboard_bit_no);
  int timer_rq = BIT(timer_bit_no);

  //load all xpm to mem - faster rendering
  load_allxpm();

  //init cursor
  cursor_init();

  //init game state in menu
  game game_ = {MENU_STATE, true};

  // load menu state
  load(game_.currState);

  // mouse packet variables 
  uint8_t packet_bytes[3];
  uint8_t byte_idx = 0;
    bool temp = true;

    int16_t x= (int16_t)(h_res/2);
    int16_t y= (int16_t)(v_res/2);  
    int16_t prev_x = x, prev_y = y; 
    
    draw_cursor(x,y); // Draw initial cursor at center
    drawImage(quit_button_pixmap, &quit_button_img, 500, 500);
    drawImage(mole_icon_pixmap, &mole_icon_img, 200, 200); 
    drawImage(quit_button_pixmap, &quit_button_img, 500, 500);

  int ipc_status, r;
  message msg;

  while (game_.running){
    //-------------------------
    // INTERRUPT LOGIC 
    //-------------------------
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d\n", r);
      continue;
    }

    // VASCO NAO MEXI NESTA FUNCAO SO A TROQUEI DE LUGAR DEPOIS FAZ DELA O Q QUISERES 
    if (is_ipc_notify(ipc_status)) {
        switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE:
                // Timer interrupt
                if (msg.m_notify.interrupts & timer_rq) {
                    timer_int_handler();
                    if (timer_counter >= 60 * sys_hz()) { // check for x seconds inactivity
                            printf("10 seconds passed\n");
                            temp = false;
                        }
                }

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
                        cursor_handle_packet(&pp);
                        drawImage(mole_icon_pixmap, &mole_icon_img, 200, 200);
                        drawImage(quit_button_pixmap, &quit_button_img, 500, 500);
                        
                        prev_x = x;
                        prev_y = y;
                        
                        x += pp.delta_x;
                        y -= pp.delta_y;

                        if (x < 0) x = 0;
                        if ((uint16_t)x >= h_res) x = (int16_t)(h_res - 1);
                        if (y < 0) y = 0;
                        if ((uint16_t)y >= v_res) y = (int16_t)(v_res - 1);



                        draw_cursor(x,y);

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
                break;
            default:
                break;
        }
    }
    //-------------------------
    // GAME LOGIC
    //-------------------------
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

  free_allxpm();
  unsubscribe_interrupts();
  vg_exit();
  return 0;
}

