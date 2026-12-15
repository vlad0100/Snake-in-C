#include <stdlib.h>
#include "game.h"
#include "highscore.h"

Game *game_create(void)
{
    Game *g = calloc(1, sizeof *g);
    if (g == NULL) return NULL;
    g->state = STATE_MENU;
    g->width = GRID_W;
    g->height = GRID_H;
    g->highScore = highscore_load(SCORE_FILE);
    return g;
}

static void game_clear(Game *g)
{
    snake_destroy(g->snake);
    food_destroy(g->food);
    g->snake = NULL;
    g->food = NULL;
}

void game_destroy(Game *g)
{
    if (g == NULL) return;
    game_clear(g);
    free(g);
}

void game_start(Game *g, Level level, bool testMode)
{
    game_clear(g);  /* free the previous round first */
    g->level = level;
    g->testMode = testMode;
    g->width = testMode ? TEST_SIZE : GRID_W;
    g->height = testMode ? TEST_SIZE : GRID_H;
    g->interval = level == LEVEL_EASY ? 0.20f : level == LEVEL_MEDIUM ? 0.13f : 0.08f;
    if (testMode) g->interval = 0.5f;
    g->timer = 0.0f;
    g->score = 0;
    g->snake = snake_create(g->width / 2, g->height / 2);
    g->food = food_create();
    if (g->snake == NULL || g->food == NULL) {
        g->state = STATE_ERROR;
        return;
    }
    food_place(g->food, g->snake, g->width, g->height);
    g->state = STATE_PLAYING;
}

static void game_step(Game *g)
{
    Position head = snake_next_head(g->snake);
    bool eating = head.x == g->food->pos.x && head.y == g->food->pos.y;

    if (head.x < 0 || head.x >= g->width || head.y < 0 || head.y >= g->height ||
        snake_hits_body(g->snake, head, eating)) {
        g->state = STATE_LOST;
        return;
    }
    if (!snake_move(g->snake, head, eating)) {
        g->state = STATE_ERROR;
        return;
    }
    if (!eating) return;

    g->score++;
    if (!g->testMode && g->score > g->highScore) {
        g->highScore = g->score;
        highscore_save(SCORE_FILE, g->highScore);
    }
    if (!food_place(g->food, g->snake, g->width, g->height))
        g->state = STATE_WON;
}

void game_update(Game *g, float dt)
{
    if (g->state != STATE_PLAYING) return;
    g->timer += dt;
    if (g->timer >= g->interval) {
        g->timer = 0.0f;  /* never do several steps at once after a freeze */
        game_step(g);
    }
}
