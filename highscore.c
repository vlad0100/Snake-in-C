#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "highscore.h"

/* a missing or malformed file counts as 0 */
int highscore_load(const char *path)
{
    char line[32];
    char *end;
    FILE *file = fopen(path, "r");
    if (file == NULL) return 0;
    if (fgets(line, sizeof line, file) == NULL) {
        fclose(file);
        return 0;
    }
    fclose(file);
    long value = strtol(line, &end, 10);
    if (end == line || value < 0 || value > 1000000) return 0;
    while (isspace((unsigned char)*end)) end++;
    return *end == '\0' ? (int)value : 0;
}

void highscore_save(const char *path, int score)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) return;
    fprintf(file, "%d\n", score);
    fclose(file);
}
