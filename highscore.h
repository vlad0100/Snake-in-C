#ifndef HIGHSCORE_H
#define HIGHSCORE_H

int highscore_load(const char *path);
void highscore_save(const char *path, int score);
#endif
