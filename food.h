#ifndef FOOD_H
#define FOOD_H
#include "snake.h"

typedef struct { Position pos; } Food;

Food *food_create(void);
void food_destroy(Food *f);
bool food_place(Food *f, const Snake *s, int width, int height);
#endif
