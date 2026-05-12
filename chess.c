#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum
{
    EMPTY = 0,
    PAWN,
    ROOK,
    BISHOP,
    KNIGHT,
    QUEEN,
    KING,
} PIECE;

int board[8][8] = {0};

void set_board()
{
    // white
    board[0][0] = ROOK;
    board[0][1] = KNIGHT;
    board[0][2] = BISHOP;
    board[0][3] = QUEEN;
    board[0][4] = KING;
    board[0][5] = BISHOP;
    board[0][6] = KNIGHT;
    board[0][7] = ROOK;
    // white pawn
    board[1][0] = PAWN;
    board[1][1] = PAWN;
    board[1][2] = PAWN;
    board[1][3] = PAWN;
    board[1][4] = PAWN;
    board[1][5] = PAWN;
    board[1][6] = PAWN;
    board[1][7] = PAWN;

    // black
    board[7][0] = -ROOK;
    board[7][1] = -KNIGHT;
    board[7][2] = -BISHOP;
    board[7][3] = -QUEEN;
    board[7][4] = -KING;
    board[7][5] = -BISHOP;
    board[7][6] = -KNIGHT;
    board[7][7] = -ROOK;

    // black pawns
    board[6][0] = -PAWN;
    board[6][1] = -PAWN;
    board[6][2] = -PAWN;
    board[6][3] = -PAWN;
    board[6][4] = -PAWN;
    board[6][5] = -PAWN;
    board[6][6] = -PAWN;
    board[6][7] = -PAWN;
}
char piece_to_char(int piece)
{
    switch (piece)
    {
    case EMPTY:
        return '.';
    case PAWN:
        return 'P';
    case ROOK:
        return 'R';
    case BISHOP:
        return 'B';
    case KNIGHT:
        return 'N';
    case QUEEN:
        return 'Q';
    case KING:
        return 'K';
    case -PAWN:
        return 'p';
    case -ROOK:
        return 'r';
    case -BISHOP:
        return 'b';
    case -KNIGHT:
        return 'n';
    case -QUEEN:
        return 'q';
    case -KING:
        return 'k';
    default:
        return '?';
    }
}
void print_board()
{
    int a = 8;
    char s = 'a';
    for (int i = 7; i >= 0; i--)
    {
        printf("%d\t", a--);
        for (int j = 0; j < 8; j++)
        {
            printf("%c\t", piece_to_char(board[i][j]));
        }
        printf("\n");
    }
    printf("\t");
    for (int i = 0; i < 8; i++)
    {
        printf("%c \t", s++);
    }
}

int is_same_color(int *currPiece, int *desPiece)
{
    if (*(currPiece) * *(desPiece) > 0)
    {
        return 1;
    }

    return 0;
}

int is_occupied(int *desPiece)
{
    if (*desPiece != EMPTY)
    {
        return 1;
    }

    return 0;
}

int *move_notation(char alpha, int num)
{
    int *ans = (int *)calloc(2, sizeof(int));
    ans[0] = num - 1;
    ans[1] = alpha - 'a';
    return ans;
}

void move_rook()
{
}
void move_kinght() {}
void move_bishop() {}
void move_queen() {}
void move_king() {}

void move_pawn(int cR, int cC, int dR, int dC, int *desPiece, int *currPiece)
{
    int possibleMoves[3][2];
    int oneTimeMove[2];
    if (*currPiece > 0)
    {
        possibleMoves[0][0] = cR + 1;
        possibleMoves[0][1] = cC;
        possibleMoves[1][0] = cR + 1;
        possibleMoves[1][1] = cC + 1;
        possibleMoves[2][0] = cR + 1;
        possibleMoves[2][1] = cC - 1;
        if (cR == 1)
        {
            oneTimeMove[0] = cR + 2;
            oneTimeMove[1] = cC;
        }
    }
    else
    {
        possibleMoves[0][0] = cR - 1;
        possibleMoves[0][1] = cC;
        possibleMoves[1][0] = cR - 1;
        possibleMoves[1][1] = cC - 1;
        possibleMoves[2][0] = cR - 1;
        possibleMoves[2][1] = cC + 1;
        if (cR == 6)
        {
            oneTimeMove[0] = cR - 2;
            oneTimeMove[1] = cC;
        }
    }
    if (!is_occupied(desPiece))
    {

        if (possibleMoves[0][0] == dR && possibleMoves[0][1] == dC)
        {
            *desPiece = *currPiece;
            *currPiece = EMPTY;
        }
        else if (dR == oneTimeMove[0] && dC == oneTimeMove[1])
        {
            *desPiece = *currPiece;
            *currPiece = EMPTY;
        }
    }
    else
    {
        if ((possibleMoves[1][0] == dR && possibleMoves[1][1] == dC) || (possibleMoves[2][0] == dR && possibleMoves[2][1] == dC))
        {
            if (!is_same_color(currPiece, desPiece))
            {
                *desPiece = *currPiece;
                *currPiece = EMPTY;
            }
        }
    }
}

void move_piece(int *currPos, int *desPos)
{
    int r1 = currPos[0];
    int c1 = currPos[1];
    int r2 = desPos[0];
    int c2 = desPos[1];

    int *currPiece = &board[r1][c1];
    int *desPiece = &board[r2][c2];

    switch (abs(*(currPiece)))
    {
    case PAWN:
        move_pawn(r1, c1, r2, c2, desPiece, currPiece);
        break;
    case ROOK:
        // move_rook(r1, c1, r2, c2);
    case KNIGHT:
        // move_kinght(r1, c1, r2, c2);
    case BISHOP:
        // move_bishop(r1, c1, r2, c2);
    case QUEEN:
        // move_queen(r1, c1, r2, c2);
    case KING:
        // move_king(r1, c1, r2, c2);
    default:
        break;
    }
}

int main()
{
    set_board();
    print_board();
    char move_curr[3];
    char move_des[3];
    printf("\nEnter current position");
    scanf("%2s", move_curr);
    printf("\nEnter destination position");
    scanf("%2s", move_des);
    char alpha_curr = move_curr[0], alpha_des = move_des[0];
    int num_curr = move_curr[1] - '0', num_des = move_des[1] - '0';

    // %[^0-9] reads characters until it hits a number
    // %d reads the remaining integer

    int *curr = move_notation(alpha_curr, num_curr);
    int *des = move_notation(alpha_des, num_des);
    move_piece(curr, des);
    free(curr);
    free(des);
    // printf("this is the ansssss \t%d\n", curr[0]);

    print_board();

    return 0;
}