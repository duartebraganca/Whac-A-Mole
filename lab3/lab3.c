#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>



int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {
  uint8_t scancode_bytes[2]; // Stores bytes of the scancode (max 2 bytes)
  uint8_t scancode_size = 0; // Tracks how many bytes we've received
  bool make = false;     // True for make codes, false for break codes
  bool esc_released = false;  // Set to true when ESC break code is detected

  int hook_id = 1;
  int policy = IRQ_REENABLE | IRQ_EXCLUSIVE;

  if (sys_irqsetpolicy(1, policy, &hook_id) != OK) {
    printf("Error subscribing to keyboard interrupts\n");
    return 1;
}

  while (!esc_released) {
      // Wait for interrupt
      int ipc_status;
      message msg;
      if (driver_receive(ANY, &msg, &ipc_status) != 0) {
          printf("driver_receive failed\n");
          continue;
      }

      if (is_ipc_notify(ipc_status)) {
          switch (_ENDPOINT_P(msg.m_source)) {
              case HARDWARE:
                  if (msg.m_notify.interrupts & (1 << hook_id)) {
                      kbc_ih() 
                      make = !(scancode & 0x80);
                      uint8_t bytes[2];
                      uint8_t size;
  
                      if (has_e0) { // Two-byte scancode
                        scancode_bytes[0] = 0xE0;
                        scancode_bytes[1] = scancode & 0xFF;
                        scancode_size = 2;
                    } else { // One-byte scancode
                        scancode_bytes[0] = scancode & 0x7F;  //pq 0x7F
                        scancode_size = 1;
                    }
  
                      kbd_print_scancode(make, size, bytes);
                      if (size == 1 && bytes[0] == 0x81) esc_released = true;
                }
                  break;
              default:
                  break;
      }
  }
  }
  // Cleanup before returning
  if (sys_irqrmpolicy(hook_id) != 0) {
      printf("Error unsubscribing from keyboard interrupts\n");
      return 1;
  }

  // Print number of sys_inb calls
  kbd_print_no_sysinb(sys_inb_count);

  return 0;
}

int(kbd_test_poll)() {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int(kbd_test_timed_scan)(uint8_t n) {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}