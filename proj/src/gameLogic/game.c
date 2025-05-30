#include "game.h"
#include "uiElements/cursor.h"

//remover este commentario mas acho q ter isto assim definido acaba por facilitar apesar de ficar ganda textao
#define BUTTON_W 150
#define BUTTON_H 100

#define START_BUTTON_X 200
#define START_BUTTON_Y 450
#define EXIT_BUTTON_X 400
#define EXIT_BUTTON_Y 450
#define SETTINGS_BUTTON_X 600
#define SETTINGS_BUTTON_Y 450


// #define RULES_BUTTON_X 100
// #define RULES_BUTTON_Y 450
// #define RULES_BUTTON_W 200
// #define RULES_BUTTON_H 550




void handle_menu_input (game *game_){

    // check if cursor is inside menu boxes
    if (_cursor.click) {
        if (cursor_inside_box(START_BUTTON_X, START_BUTTON_Y, BUTTON_W, BUTTON_H)) {
            printf("Start button clicked\n");
            game_->currState = MAIN_GAME_STATE;
        }
        else if (cursor_inside_box(SETTINGS_BUTTON_X, SETTINGS_BUTTON_Y, BUTTON_W, BUTTON_H)) {
            printf("Settings button clicked\n");
            game_->currState = SETTINGS_STATE;
        }
        // else if (cursor_inside_box(RULES_BUTTON_X, RULES_BUTTON_Y, RULES_BUTTON_W, RULES_BUTTON_H)) {
        //     printf("Rules button clicked\n");
        //     game_->currState = RULES_STATE;
        // }
        else if (cursor_inside_box(EXIT_BUTTON_X, EXIT_BUTTON_Y, BUTTON_W, BUTTON_H)) {
            printf("Exit button clicked\n");
            game_->currState = EXIT_STATE;
        }
    }
}

void handle_game_input (game *game_){
    printf("placeholder for game input \n");

    //game logic (placeholder for now)
    if (_cursor.click)
     game_->currState = MENU_STATE; 

    // IMPORT FUNCTIONS FROM MOLE.H

}

void handle_settings_input (game *game_){
    printf("loading settings input \n");

    settings_input(_cursor); //funçao em settings.c, ainda nao sei se meto diretamente aqui ou se deixo noutra file
}

// void handle_rules_input (game *game_){
//     printf("placeholder for rules input");
// }


void load(gameState state) {
switch(state) {
    case MENU_STATE:
        // placeholder for drawing menu xpm
        printf("Loading menu state\n");
        drawImage(whackMenu_pixmap, &whackMenu_img, 0, 0);
        break;
    case MAIN_GAME_STATE:
        // placeholer
        printf("Loading main game state\n");
        // REPLACE WITH GAME BG
        vg_draw_rectangle(0, 0, h_res, v_res, 0x228B22);
        break;
    case SETTINGS_STATE:
        // placeholer
        draw_settings_menu();
        printf("Loading settings state\n");
        break;
    // case RULES_STATE:
    //     // placeholer
    //     printf("Loading rules state\n");
    //     break;
    case EXIT_STATE:
        // placeholer
        printf("Exiting game\n");
        break;
    }
}
