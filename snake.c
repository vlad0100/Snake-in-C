#include <stdlib.h>
#include "snake.h"

#define START_LENGTH 3
#define START_CAPACITY 4

Snake *snake_create(int startX, int startY)
{
    Snake *s = calloc(1, sizeof *s);
    if (s == NULL) return NULL;
    s->body = malloc(START_CAPACITY * sizeof *s->body);
    if (s->body == NULL) {
        free(s);
        return NULL;
    }
    s->capacity = START_CAPACITY;
    s->length = START_LENGTH;
    s->dir = DIR_RIGHT;
    for (int i = 0; i < s->length; i++) {
        s->body[i].x = startX - i;
        s->body[i].y = startY;
    }
    return s;
}

void snake_destroy(Snake *s)
{
    if (s == NULL) return;
    free(s->body);
    free(s);
}

static bool opposite(Direction a, Direction b)
{
    return (a == DIR_UP && b == DIR_DOWN) || (a == DIR_DOWN && b == DIR_UP) ||
           (a == DIR_LEFT && b == DIR_RIGHT) || (a == DIR_RIGHT && b == DIR_LEFT);
}

void snake_turn(Snake *s, Direction d)
{
    /* compare with the last planned direction, so two fast keys cannot reverse */
    Direction last = s->turnCount > 0 ? s->turns[s->turnCount - 1] : s->dir;
    if (s->turnCount >= 2 || d == last || opposite(d, last)) return;
    s->turns[s->turnCount++] = d;
}

Position snake_next_head(Snake *s)
{
    if (s->turnCount > 0) {
        s->dir = s->turns[0];
        s->turns[0] = s->turns[1];
        s->turnCount--;
    }
    Position p = s->body[0];
    if (s->dir == DIR_UP) p.y--;
    else if (s->dir == DIR_DOWN) p.y++;
    else if (s->dir == DIR_LEFT) p.x--;
    else p.x++;
    return p;
}

bool snake_hits_body(const Snake *s, Position p, bool growing)
{
    /* if not growing, the tail leaves its cell during this step */
    int count = growing ? s->length : s->length - 1;
    for (int i = 0; i < count; i++)
        if (s->body[i].x == p.x && s->body[i].y == p.y) return true;
    return false;
}

bool snake_occupies(const Snake *s, Position p)
{
    return snake_hits_body(s, p, true);
}

bool snake_move(Snake *s, Position head, bool grow)
{
    if (grow) {
        if (s->length == s->capacity) {
            int newCapacity = s->capacity * 2;
            Position *tmp = realloc(s->body, newCapacity * sizeof *tmp);
            if (tmp == NULL) return false;
            s->body = tmp;
            s->capacity = newCapacity;
        }
        s->length++;
    }
    for (int i = s->length - 1; i > 0; i--)
        s->body[i] = s->body[i - 1];
    s->body[0] = head;
    return true;
}
