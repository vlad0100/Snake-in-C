# Snake (C + raylib)

## Dependencies and build (Windows, MSYS2 UCRT64 terminal)
    pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
    gcc -std=c99 -Wall -Wextra *.c -o snake.exe -lraylib -lopengl32 -lgdi32 -lwinmm
    ./snake.exe

## Controls
1/2/3: easy/medium/hard. T: test mode. Arrows or WASD: move.
P: pause. R: restart. M: menu. Esc: exit. F or F11: fullscreen.

Test mode is a 4x4 board at slow speed with the same game logic. It does not save the high score.

## Memory check (Linux or WSL, with raylib installed)
    gcc -g *.c -o snake -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
    valgrind --leak-check=full ./snake

Reports coming from graphics driver libraries are not from our code.
Result: (paste report here)

## Main data structures
- Position: x, y of a grid cell.
- Snake: heap array of Position (head first), length, capacity (doubled with realloc), direction, turn queue.
- Food: its Position.
- Game: pointers to Snake and Food, state and level enums, score, timer. Passed by pointer.

## Test checklist
| Test | Observed result |
|---|---|
| Opposite keys and fast turns | |
| Growth past capacity 4 (realloc) | |
| Memory checker over several restarts | |
| Several foods: body order, +1 each | |
| All four walls and own body | |
| Move into the vacating tail cell | |
| Test mode: food placement and win | |
| Pause, lose, restart: score, length, speed reset | |
| No high-score file, new record, reopen, bad contents | |

## Known issues
(fill in after testing)

## Contributions
| Name | Functions / modules | Tests performed |
|---|---|---|
| | snake.c, game rules | |
| | food.c, highscore.c, input.c, draw.c | |
