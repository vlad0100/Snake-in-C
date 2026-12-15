#include "raylib.h"
#include "input.h"

void input_handle(Game *g)
{
    if (g->state == STATE_MENU) {
        if (IsKeyPressed(KEY_ONE)) game_start(g, LEVEL_EASY, false);
        else if (IsKeyPressed(KEY_TWO)) game_start(g, LEVEL_MEDIUM, false);
        else if (IsKeyPressed(KEY_THREE)) game_start(g, LEVEL_HARD, false);
        else if (IsKeyPressed(KEY_T)) game_start(g, LEVEL_EASY, true);
        return;
    }
    if (IsKeyPressed(KEY_M)) {
        g->state = STATE_MENU;
        return;
    }
    if (IsKeyPressed(KEY_R)) {
        game_start(g, g->level, g->testMode);
        return;
    }
    if (IsKeyPressed(KEY_P)) {
        if (g->state == STATE_PLAYING) g->state = STATE_PAUSED;
        else if (g->state == STATE_PAUSED) g->state = STATE_PLAYING;
    }
    if (g->state != STATE_PLAYING) return;

    /* read keys in the order they were pressed */
    int key;
    while ((key = GetKeyPressed()) != 0) {
        if (key == KEY_UP || key == KEY_W) snake_turn(g->snake, DIR_UP);
        else if (key == KEY_DOWN || key == KEY_S) snake_turn(g->snake, DIR_DOWN);
        else if (key == KEY_LEFT || key == KEY_A) snake_turn(g->snake, DIR_LEFT);
        else if (key == KEY_RIGHT || key == KEY_D) snake_turn(g->snake, DIR_RIGHT);
    }
}
