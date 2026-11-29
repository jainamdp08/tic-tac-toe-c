#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void print_board(const char board[9])
{
    printf("\n %c | %c | %c\n", board[0], board[1], board[2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c\n", board[3], board[4], board[5]);
    printf("---+---+---\n");
    printf(" %c | %c | %c\n\n", board[6], board[7], board[8]);
}

static int has_won(const char board[9], char player)
{
    const int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    for (int i = 0; i < 8; i++) {
        if (board[lines[i][0]] == player &&
            board[lines[i][1]] == player &&
            board[lines[i][2]] == player) {
            return 1;
        }
    }
    return 0;
}

/* Return a board index, -1 for invalid input, or -2 at end of input. */
static int read_move(void)
{
    char line[64];
    if (fgets(line, sizeof line, stdin) == NULL) {
        return -2;
    }

    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int ch;
        do {
            ch = getchar();
        } while (ch != '\n' && ch != EOF);
        return -1;
    }

    const char *input = line;
    while (isspace((unsigned char)*input)) {
        input++;
    }
    if (*input < '1' || *input > '9') {
        return -1;
    }

    int square = *input++ - '1';
    while (isspace((unsigned char)*input)) {
        input++;
    }
    return *input == '\0' ? square : -1;
}

int main(void)
{
    char board[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    char player = 'X';
    int moves = 0;

    puts("Tic-Tac-Toe");
    puts("Two players take turns choosing a square from 1 to 9.");
    print_board(board);

    while (moves < 9) {
        printf("Player %c, choose a square: ", player);
        fflush(stdout);
        int square = read_move();

        if (square == -2) {
            puts("\nGame ended.");
            return 0;
        }
        if (square == -1) {
            puts("Enter one number from 1 to 9.");
            continue;
        }
        if (board[square] == 'X' || board[square] == 'O') {
            puts("That square is already taken.");
            continue;
        }

        board[square] = player;
        moves++;
        print_board(board);

        if (has_won(board, player)) {
            printf("Player %c wins!\n", player);
            return 0;
        }
        player = player == 'X' ? 'O' : 'X';
    }

    puts("It's a draw!");
    return 0;
}
