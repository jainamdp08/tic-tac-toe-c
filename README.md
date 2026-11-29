# Tic-Tac-Toe in C

A terminal game for two players sharing a keyboard. Player X goes first. Enter the number of an open square on your turn. Get three marks in a row, column, or diagonal to win. If all nine squares fill with no winner, the game is a draw.

## Build and run

With GCC on Windows (PowerShell):

```powershell
gcc -std=c11 -Wall -Wextra -pedantic tic_tac_toe.c -o tic_tac_toe.exe
.\tic_tac_toe.exe
```

With GCC or Clang on macOS or Linux:

```sh
cc -std=c11 -Wall -Wextra -pedantic tic_tac_toe.c -o tic_tac_toe
./tic_tac_toe
```

## Try a round

Enter `1, 4, 2, 5, 3` one number per turn. X wins by filling the top row.

## How it works

- `print_board` displays a nine-element character array as a 3 by 3 grid.
- `read_move` checks the input and converts a square number to an array index.
- `has_won` checks the eight possible winning lines after each valid move.
- `main` rejects occupied squares, switches players, and detects a draw.
