#include <lcom/lcf.h>
#include <lcom/lab3.h>


#include <stdbool.h>
#include <stdint.h>

extern int sys_inb_counter;
extern bool has_e0;
extern uint8_t scancode;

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
  int r;
  int bit_no = 1;
  int rq = BIT(bit_no);
  int policy = IRQ_REENABLE | IRQ_EXCLUSIVE;
  if (sys_irqsetpolicy(1, policy, &bit_no) != OK) {
      printf("Error setting timer interrupt policy\n");
      return -1;
    }
  while (!esc_released) {
      int ipc_status;
      message msg;
      if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
        printf("driver_receive failed with: %d\n", r);
        continue;
      }
      if (is_ipc_notify(ipc_status)) {
          switch (_ENDPOINT_P(msg.m_source)) {
              case HARDWARE:
                  if (msg.m_notify.interrupts & rq) {
                      kbc_ih();
                      make = !(scancode & 0x80);
                      if (has_e0) { // Two-byte scancode
                        scancode_bytes[0] = 0xE0;
                        scancode_bytes[1] = scancode;
                        scancode_size = 2;
                    } else { // One-byte scancode
                        scancode_bytes[0] = scancode;
                        scancode_size = 1;
                    }
                      kbd_print_scancode(make, scancode_size, scancode_bytes);
                      if (scancode_size == 1 && scancode_bytes[0] == 0x81) esc_released = true;
                }
                  break;
              default:
                  break;
            }
      }
  }
  if (sys_irqrmpolicy(&bit_no) != OK) {
    printf("Error removing timer interrupt policy\n");
    return -1;
  }

  kbd_print_no_sysinb(sys_inb_counter);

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
