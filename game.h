#ifndef GAME_H
#define GAME_H
#include "snake.h"
#include "food.h"

#define CELL 32
#define HUD 40
#define GRID_W 20
#define GRID_H 15
#define TEST_SIZE 4
#define SCORE_FILE "highscore.txt"

typedef enum { STATE_MENU, STATE_PLAYING, STATE_PAUSED, STATE_LOST, STATE_WON, STATE_ERROR } State;
typedef enum { LEVEL_EASY, LEVEL_MEDIUM, LEVEL_HARD } Level;

typedef struct {
    Snake *snake;
    Food *food;
    State state;
    Level level;
    int width, height;
    int score, highScore;
    bool testMode;
    float interval;  /* seconds per step */
    float timer;
} Game;

Game *game_create(void);
void game_destroy(Game *g);
void game_start(Game *g, Level level, bool testMode);
void game_update(Game *g, float dt);
#endif
