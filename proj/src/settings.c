#include "settings.h"
#include "mouse.h"      
#include <lcom/lcf.h>    
#include <stdint.h>      
#include <stdbool.h>   
#include <stdio.h>
#include <lcom/lab4.h>
#include "i8042.h"

// default mouse sensitivity
int mouse_sensitivity = 1;

void draw_sensitivity_slider(int sensitivity) {
    printf("Mouse Sensitivity: %dx\n", sensitivity);

    printf("[%-*s]\n", 5, sensitivity == 1 ? "*" : sensitivity == 2 ? "**" : sensitivity == 3 ? "***" : sensitivity == 4 ? "****" : "*****");

    uint8_t bit_no;
    if (mouse_subscribe(&bit_no) != 0) {
        printf("Error subscribing to mouse interrupts\n");
        return;
    }

    int irq_set = BIT(bit_no);
    int ipc_status, r;
    message msg;
    struct packet pp;
    uint8_t packet_bytes[3];
    uint8_t byte_idx = 0;

    while (true) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d\n", r);
            continue;
        }

        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & irq_set) {
                        mouse_ih();
                        packet_bytes[byte_idx++] = mouse_byte;

                        if (byte_idx == 3) {
                            byte_idx = 0;
                            process_packet(&pp, packet_bytes);

                            if (pp.lb) { // botao esquerdo diminui sensibilidade
                                if (sensitivity > 1) {
                                    sensitivity--;
                                    printf("Mouse Sensitivity: %dx\n", sensitivity);
                                    printf("[%-*s]\n", 5, sensitivity == 1 ? "*" : sensitivity == 2 ? "**" : sensitivity == 3 ? "***" : sensitivity == 4 ? "****" : "*****");
                                }
                            } else if (pp.rb) { // botao direito aumenta 
                                if (sensitivity < 5) {
                                    sensitivity++;
                                    printf("Mouse Sensitivity: %dx\n", sensitivity);
                                    printf("[%-*s]\n", 5, sensitivity == 1 ? "*" : sensitivity == 2 ? "**" : sensitivity == 3 ? "***" : sensitivity == 4 ? "****" : "*****");
                                }
                            }

                            if (pp.mb) { // botao do meio sai do slider
                                printf("Exiting sensitivity slider\n");
                                mouse_sensitivity = sensitivity;
                                mouse_unsubscribe();
                                return;
                            }
                        }
                    }
                    break;
                default:
                    break;
            }
        }
    }
}

void handle_slider_input(int new_sensitivity) {
    // Update sensitivity level
    mouse_sensitivity = new_sensitivity;
    printf("Updated Mouse Sensitivity to %dx\n", mouse_sensitivity);
}

int get_user_input() {
    return 3;
}

void settings_menu() {
    int sensitivity = mouse_sensitivity;

    // desenha settings
    printf("Settings Menu\n");
    draw_sensitivity_slider(sensitivity);

    int new_sensitivity = get_user_input(); 
    if (new_sensitivity >= 1 && new_sensitivity <= 5) {
        handle_slider_input(new_sensitivity);
    }
}
