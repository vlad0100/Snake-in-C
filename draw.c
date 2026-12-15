#include <stddef.h>
#include "raylib.h"
#include "draw.h"

static void draw_menu(const Game *g)
{
    DrawText("SNAKE", 40, 60, 40, BLACK);
    DrawText("1 - Easy", 40, 140, 20, BLACK);
    DrawText("2 - Medium", 40, 170, 20, BLACK);
    DrawText("3 - Hard", 40, 200, 20, BLACK);
    DrawText("T - TEST MODE (4x4 board, slow)", 40, 230, 20, BLACK);
    DrawText("F - Fullscreen    Esc - Exit", 40, 260, 20, BLACK);
    DrawText(TextFormat("High score: %d", g->highScore), 40, 320, 20, BLACK);
}

void draw_game(const Game *g)
{
    ClearBackground(RAYWHITE);
    if (g->state == STATE_MENU) {
        draw_menu(g);
        return;
    }
    if (g->state == STATE_ERROR) {
        DrawText("Out of memory. Press M.", 40, 100, 20, BLACK);
        return;
    }

    DrawText(TextFormat("Score: %d  Length: %d  Best: %d%s", g->score, g->snake->length,
                        g->highScore, g->testMode ? "  [TEST]" : ""), 10, 10, 20, BLACK);
    DrawRectangleLines(0, HUD, g->width * CELL, g->height * CELL, BLACK);

    for (int i = 0; i < g->snake->length; i++) {
        Position p = g->snake->body[i];
        /* the head is solid and bigger than the body cells */
        int gap = i == 0 ? 1 : 4;
        DrawRectangle(p.x * CELL + gap, HUD + p.y * CELL + gap,
                      CELL - 2 * gap, CELL - 2 * gap, BLACK);
    }
    if (g->state != STATE_WON)
        DrawCircle(g->food->pos.x * CELL + CELL / 2,
                   HUD + g->food->pos.y * CELL + CELL / 2, CELL / 4, BLACK);

    const char *message = NULL;
    if (g->state == STATE_PAUSED) message = "PAUSED - P to resume";
    else if (g->state == STATE_LOST) message = "GAME OVER - R restart, M menu";
    else if (g->state == STATE_WON) message = "YOU WIN! - R restart, M menu";
    if (message != NULL) {
        DrawRectangle(0, 200, GRID_W * CELL, 50, RAYWHITE);
        DrawText(message, 40, 215, 20, BLACK);
    }
}
