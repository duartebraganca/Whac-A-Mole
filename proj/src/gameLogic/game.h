typedef enum {
    MENU_STATE,
    MAIN_GAME_STATE,
    SETTINGS_STATE,
    RULES_STATE,
    EXIT_STATE
} gameState;

typedef struct {
    gameState currState;
    bool running; 
} game;
