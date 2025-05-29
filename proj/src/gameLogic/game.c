#include "game.h"
#include "uiElements/cursor.h"

#define START_COORDS_BOX = (100,200,200,50);
#define SETTINGS_COORDS_BOX = (100,270,200,50);
#define RULES_COORDS_BOX = (100,340,200,50);
#define EXIT_BOX_COORDS_BOX = (100, 410, 200, 50);

void handle_menu_input (&game game_){
    printf ("loading menu input");

    // check if cursor is inside menu boxes
    if (_cursor.click){
        if (cursor_inside_box(START_COORDS_BOX))
            game_.state->currState = MAIN_GAME_STATE;
        else if (cursor_inside_box(SETTINGS_COORDS_BOX))
            game_.state->currState = SETTINGS_STATE;
        else if (cursor_inside_box(RULES_COORDS_BOX))
            game_.state->currState = RULES_STATE;
        else if (cursor_inside_box(EXIT_BOX_COORDS_BOX))
            game_.state->currState = EXIT_STATE;
    }
}
void handle_game_input (&game game_){
    printf("placeholder for game input");
}
void handle_settings_input (&game game_){
    printf("placeholder for settings input");
}
void handle_rules_input (&game game_){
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