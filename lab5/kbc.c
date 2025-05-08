#include "kbc.h"
#include <lcom/lcf.h>
#include <minix/sysutil.h>

// KBC ports
#define KBC_STAT_REG 0x64
#define KBC_OUT_BUF 0x60

// KBC status register bits
#define KBC_STAT_OBF BIT(0)  // Output buffer full
#define KBC_STAT_IBF BIT(1)  // Input buffer full
#define KBC_STAT_AUX BIT(5)  // Mouse data
#define KBC_STAT_TIMEOUT BIT(6)  // Timeout error
#define KBC_STAT_PARITY BIT(7)  // Parity error

// KBC commands
#define KBC_READ_CMD 0x20
#define KBC_WRITE_CMD 0x60

// Maximum number of attempts
#define MAX_ATTEMPTS 10

int (kbc_read_scancode)(uint8_t *scancode) {
    uint8_t status;
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        // Read status register
        if (kbc_read_status(&status) != 0) {
            return 1;
        }

        // Check if output buffer is full and data is from keyboard
        if ((status & KBC_OUT_BUF_FULL) && !(status & KBC_AUX)) {
            // Read scancode from output buffer
            if (kbc_read_data(scancode) != 0) {
                return 1;
            }

            // Check for errors
            if (status & (KBC_TIMEOUT_ERROR | KBC_PARITY_ERROR)) {
                return 1;
            }

            return 0;
        }

        // Small delay to prevent CPU hogging
        tickdelay(micros_to_ticks(KBC_TIMEOUT));
        attempts++;
    }

    return 1; // Timeout
} 
