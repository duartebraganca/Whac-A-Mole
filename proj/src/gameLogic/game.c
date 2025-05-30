#include "game.h"
#include "uiElements/cursor.h"

#define BUTTON_W 150
#define BUTTON_H 100
#define START_BUTTON_X 200
#define START_BUTTON_Y 450
#define EXIT_BUTTON_X 400
#define EXIT_BUTTON_Y 450
#define SETTINGS_BUTTON_X 600
#define SETTINGS_BUTTON_Y 450

void handle_menu_input(game *game_) {
    if (_cursor.click) {
        if (cursor_inside_box(START_BUTTON_X, START_BUTTON_Y, BUTTON_W, BUTTON_H)) {
            printf("Start button clicked\n");
            game_->currState = MAIN_GAME_STATE;
        }
        else if (cursor_inside_box(SETTINGS_BUTTON_X, SETTINGS_BUTTON_Y, BUTTON_W, BUTTON_H)) {
            printf("Settings button clicked\n");
            game_->currState = SETTINGS_STATE;
        }
        else if (cursor_inside_box(EXIT_BUTTON_X, EXIT_BUTTON_Y, BUTTON_W, BUTTON_H)) {
            printf("Exit button clicked\n");
            game_->currState = EXIT_STATE;
        }
    }
}

void handle_game_input(game *game_) {
    // Only handle input if game is active
    if (moles_is_game_over()) {
        // Allow ESC to return to menu from game over screen
        return; 
    }

    // Check for mole collisions on click
    if (_cursor.click) {
        mole_check_collision(_cursor.x, _cursor.y);
    }
}

void handle_settings_input(game *game_) {
    printf("loading settings input \n");
    // Implement settings logic here
    settings_input(_cursor);
}

void load(gameState state) {
    switch(state) {
        case MENU_STATE:
            drawImage(whackMenu_pixmap, &whackMenu_img, 0, 0);
            break;
            
        case MAIN_GAME_STATE:
            // Draw background once
            vg_draw_rectangle(0, 0, h_res, v_res, 0x228B22); // REPLACE WITH BG XPM
            
            // Initialize moles (NEED TO FETCH DIFFICULTY FROM SETTINGS, INJECT HERE)
            moles_init(MEDIUM);
            break;

        case SETTINGS_STATE:
            draw_settings_menu();
            printf("Loading settings state\n");
            break;
            
        case EXIT_STATE:
            printf("Exiting game\n");
            break;
    }
}
