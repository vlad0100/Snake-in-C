#include <stdio.h>
#include "raylib.h"
#include "game.h"
#include "input.h"
#include "draw.h"

int main(void)
{
    Game *game = game_create();
    if (game == NULL) {
        printf("Could not allocate the game.\n");
        return 1;
    }
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(GRID_W * CELL, GRID_H * CELL + HUD, "Snake");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_F) || IsKeyPressed(KEY_F11)) ToggleBorderlessWindowed();
        input_handle(game);
        game_update(game, GetFrameTime());
        BeginDrawing();
        ClearBackground(RAYWHITE);

        /* scale the picture to the window and keep it centred */
        float w = GRID_W * CELL, h = GRID_H * CELL + HUD;
        float sx = GetScreenWidth() / w, sy = GetScreenHeight() / h;
        Camera2D camera = { 0 };
        camera.zoom = sx < sy ? sx : sy;
        camera.offset.x = (GetScreenWidth() - w * camera.zoom) / 2;
        camera.offset.y = (GetScreenHeight() - h * camera.zoom) / 2;

        BeginMode2D(camera);
        draw_game(game);
        EndMode2D();
        EndDrawing();
    }

    CloseWindow();
    game_destroy(game);
    return 0;
}
