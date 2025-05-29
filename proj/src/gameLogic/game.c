#include "game.h"
#include "uiElements/cursor.h"

//remover este commentario mas acho q ter isto assim definido acaba por facilitar apesar de ficar ganda textao
#define START_BUTTON_X 100
#define START_BUTTON_Y 200
#define START_BUTTON_W 200
#define START_BUTTON_H 50

#define SETTINGS_BUTTON_X 100
#define SETTINGS_BUTTON_Y 270
#define SETTINGS_BUTTON_W 200
#define SETTINGS_BUTTON_H 50

#define RULES_BUTTON_X 100
#define RULES_BUTTON_Y 340
#define RULES_BUTTON_W 200
#define RULES_BUTTON_H 50

#define EXIT_BUTTON_X 100
#define EXIT_BUTTON_Y 410
#define EXIT_BUTTON_W 200
#define EXIT_BUTTON_H 50

void handle_menu_input (game *game_){
    printf ("loading menu input");

    // check if cursor is inside menu boxes
    if (_cursor.click) {
        if (cursor_inside_box(START_BUTTON_X, START_BUTTON_Y, START_BUTTON_W, START_BUTTON_H)) {
            printf("Start button clicked\n");
            game_->currState = MAIN_GAME_STATE;
        }
        else if (cursor_inside_box(SETTINGS_BUTTON_X, SETTINGS_BUTTON_Y, SETTINGS_BUTTON_W, SETTINGS_BUTTON_H)) {
            printf("Settings button clicked\n");
            game_->currState = SETTINGS_STATE;
        }
        else if (cursor_inside_box(RULES_BUTTON_X, RULES_BUTTON_Y, RULES_BUTTON_W, RULES_BUTTON_H)) {
            printf("Rules button clicked\n");
            game_->currState = RULES_STATE;
        }
        else if (cursor_inside_box(EXIT_BUTTON_X, EXIT_BUTTON_Y, EXIT_BUTTON_W, EXIT_BUTTON_H)) {
            printf("Exit button clicked\n");
            game_->currState = EXIT_STATE;
        }
    }
}

void handle_game_input (game *game_){
    printf("placeholder for game input");
}

void handle_settings_input (game *game_){
    printf("loading settings input");

    if (pp.lb) { // botao esquerdo
        if (cursor_inside_box(150, 150, 500, 50)) {
            game_settings.mouse_sensitivity++;
        } else if (cursor_inside_box(150, 250, 500, 50)) {
            game_settings.difficulty++;
        } else if (cursor_inside_box(150, 450, 500, 50)) {
            // voltar para o menu
        }
    }
}

void handle_rules_input (game *game_){
    printf("placeholder for rules input");
}


void load(gameState state) {
switch(state) {
    case MENU_STATE:
        // placeholder for drawing menu xpm
        printf("Loading menu state\n");
        break;
    case MAIN_GAME_STATE:
        // placeholer
        printf("Loading main game state\n");
        break;
    case SETTINGS_STATE:
        // placeholer
        printf("Loading settings state\n");
        break;
    case RULES_STATE:
        // placeholer
        printf("Loading rules state\n");
        break;
    case EXIT_STATE:
        // placeholer
        printf("Exiting game\n");
        break;
    }
}
