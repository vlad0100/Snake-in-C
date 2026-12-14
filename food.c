#include <stdlib.h>
#include "raylib.h"
#include "food.h"

Food *food_create(void)
{
    return calloc(1, sizeof(Food));
}

void food_destroy(Food *f)
{
    free(f);
}

/* picks a random free cell; returns false if the board is full */
bool food_place(Food *f, const Snake *s, int width, int height)
{
    int freeCells = width * height - s->length;
    if (freeCells <= 0) return false;
    int target = GetRandomValue(0, freeCells - 1);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Position p = { x, y };
            if (snake_occupies(s, p)) continue;
            if (target == 0) {
                f->pos = p;
                return true;
            }
            target--;
        }
    }
    return false;
}
