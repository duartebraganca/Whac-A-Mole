#include "lcom/lcf.h"
#include "timer.h"
#include "keyboard.h" 
#include "mouse.h"
#include "video_gr.h"
#include "i8042.h"
#include "i8254.h"
#include "lab2.h"

int main (int argc, char* argv[]){
    lcf_set_language ("EN-US");

    //init dd
    if (vg_init(0x105) == NULL){
        fprintf(stderr, "error001 : error initializing video graphics mode");
        return 1;
    }
    if (mouse_subscribe(NULL)!=0){
        fprintf(stderr, "error002 : error subscribing mouse interrupts");
        return 2;
    }
    if (keyboard_subscribe_int(NULL)!=0){
        fprintf(stderr, "error003 : error subscribing kbd interrupts");
        return 3;
    }
    if (timer_subscribe_int(NULL)!=0){
        fprintf(stderr, "error004 : error subscribing timer interrupts");
        return 4;
    }

    //TODO: main loop 

    //cleanup dd 
    vg_exit();
    mouse_unsubscribe();
    keyboard_unsubscribe_int();
    timer_unsubscribe_int();

}