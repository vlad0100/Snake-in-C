#ifndef SNAKE_H
#define SNAKE_H
#include <stdbool.h>

typedef struct { int x, y; } Position;
typedef enum { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direction;

typedef struct {
    Position *body;      /* heap array, body[0] is the head */
    int length;          /* used segments */
    int capacity;        /* allocated segments */
    Direction dir;       /* direction of the last step */
    Direction turns[2];  /* turns waiting for the next ticks */
    int turnCount;
} Snake;

Snake *snake_create(int startX, int startY);
void snake_destroy(Snake *s);
void snake_turn(Snake *s, Direction d);
Position snake_next_head(Snake *s);   /* also applies the next waiting turn */
bool snake_hits_body(const Snake *s, Position p, bool growing);
bool snake_move(Snake *s, Position head, bool grow);
bool snake_occupies(const Snake *s, Position p);
#endif
