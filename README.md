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
| Opposite keys and fast turns | The snake ignores the opposite key and doesn't reverse into itself, even with two quick keys |
| Growth past capacity (realloc) | The snake grew from 3 to 16 segments in test mode and the body stayed intact |
| Memory checker over several restarts | Valgrind: no memory from our code is lost, see the section below |
| Several foods: body order, +1 each | Length grows by 1 for every food eaten, the body stays in order |
| All four walls and own body | Each one shows GAME OVER |
| Move into the vacating tail cell | The game continues and the snake does not die |
| Test mode: food placement and win | YOU WIN appeared at length 16 on the 4x4 board, score 13 |
| Pause, lose, restart: score, length, speed reset | After R the score is 0, the length is 3 and the speed is the same as at the start |
| No high-score file, new record, reopen, bad contents | Without a file the best score is 0. A new record is saved and shown after reopening. With "abc" in the file, Best is 0 and the game doesn't crash |

## Known issues
None found during testing.

## Memory check
Tool: Valgrind (--leak-check=full --show-leak-kinds=all), Ubuntu on WSL, game compiled with -g.
Test: played on easy, ate food, lost, restarted several times, went back to the menu, closed the window.
Result: ERROR SUMMARY: 1 error. 56 bytes definitely lost (+56 indirect), allocated by the system graphics libraries; the call stack has no function from our code. Searching the report for our files (snake.c, game.c, food.c, highscore.c, main.c, input.c, draw.c) returned nothing, so everything we allocate is freed on restart and on exit.

## Contributions
| Name | Functions / modules | Tests performed |
|---|---|---|
| Nicolaev Vladislav | snake.c, game.c, main.c (snake movement and growth, game rules, difficulty levels, main loop, fullscreen) | Opposite keys and fast turns, growth and realloc, walls and body collision, tail cell, pause and restart, test mode, memory check with Valgrind |
| Grecu Maxim | food.c, highscore.c, input.c, draw.c | Opposite keys, several foods, walls and body, test mode, pause/restart, high-score file |