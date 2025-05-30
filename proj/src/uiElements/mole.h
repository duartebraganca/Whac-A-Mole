#ifndef _MOLE_H_
#define _MOLE_H_

#include <stdint.h>
#include <stdbool.h>
#include "labDrivers/video/video_gr.h"
struct packet; 

typedef struct {
    int16_t x, y;
    bool hammered;
    bool visible;
    int time_up; //will be randomized
    bool gameOver;
} mole;

// global MOLE

// global TIME UP OPTIONS (EASY / MEDIUM / HARD) -> changeable in settings

//function declarations
#endif