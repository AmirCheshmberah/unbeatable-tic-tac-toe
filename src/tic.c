#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <ctype.h>
#include <stdbool.h>
#include "tic.h"

#define INF 999999

int main()
{
    game_menu();
    return 0;
}

void game_menu()
{
    uint8_t input;
    printf("\t\t TIC-TAC-TOE\n");
    printf("Select game mode\n");
    printf("1) One Player (Play with computer)\n");
    printf("2) Two Player\n");
    printf("0) EXIT\n");
    do
    {
        printf(">>> ");
        scanf("%hhd", &input);
        if (input == 0)
            exit(0);
    } while (input != 1 && input != 2);

    switch (input)
    {
    case 1:
        reload_board();
        human_vs_ai();
        break;
    case 2:
        reload_board();
        two_player();
        break;
    default:
        printf("invalid input");
        break;
    }
}

void two_player()
{
    player players[2];
    uint8_t player_move, play_count = 0, result = 0;
    char sign;
    printf("player \'X\' Enter your name: ");
    scanf("%29s", players[0].name);

    printf("player \'O\' Enter your name: ");
    scanf("%29s", players[1].name);
    while (play_count < 9 && !result)
    {
        printf("\n");
        printf("%s : X\t  ", players[0].name);
        printf("%s : O\n", players[1].name);
        display_board();
        do
        {
            printf("\n--- Choose number --- \n");
            if (play_count % 2 == 0)
            {
                printf("%s: ", players[0].name);
                sign = 'X';
            }
            else
            {
                printf("%s: ", players[1].name);
                sign = 'O';
            }
            scanf("%hhd", &player_move);
        } while (player_move > 9 || player_move < 1);

        // updating play board
        int row = (player_move - 1) / SIZE;
        int column = (player_move - 1) % SIZE;
        if (play_board[row][column] != 'X' && play_board[row][column] != 'O')
        {
            play_board[row][column] = sign;
            play_count++;
        }
        else
            printf("\nThis Position already filled\n");

        result = check_win();
        if (result == 1)
        {
            display_board();
            printf("\n**** %s : X WON ****\n\n", players[0].name);
        }
        else if (result == 2)
        {
            display_board();
            printf("\n**** %s : O WON ****\n\n", players[1].name);
        }
    }
    if (play_count == 9 && result == 0)
    {
        display_board();
        printf("--- TIE!---\n");
    }
    game_menu();
}

void human_vs_ai()
{
    uint8_t player_move, play_count = 0, result = 0;
    while (play_count < 9 && !result)
    {
        printf("\n");
        display_board();
        do // human turn
        {
            printf("\n--- Choose number --- \n");
            printf(">>> ");
            scanf("%hhd", &player_move);
        } while (player_move > 9 || player_move < 1);

        // updating play board
        int row = (player_move - 1) / SIZE;
        int column = (player_move - 1) % SIZE;
        if (play_board[row][column] != 'X' && play_board[row][column] != 'O')
        {
            play_board[row][column] = 'X';
            play_count++;
        }
        else
            printf("\nThis Position already filled\n");

        // AI turn
        if (play_count < 9 && play_count % 2 == 1)
        {
            int best_score = -INF, ai_row = 0, ai_col = 0;
            for(int i = 0; i < SIZE; i++)
            {
                for(int j = 0; j < SIZE; j++)
                {
                    if(play_board[i][j] != 'X' && play_board[i][j] != 'O')
                    {
                        char board_position = play_board[i][j];
                        play_board[i][j] = 'O';
                        int score = minimax(0, -INF, INF, false);
                        play_board[i][j] = board_position;

                        if(score > best_score)
                        {
                            best_score = score;
                            ai_row = i;
                            ai_col = j;
                        }
                    }
                }
            }
            //updating board
            play_board[ai_row][ai_col] = 'O';
            play_count++;
        }

        result = check_win();
        if (result == 1)
        {
            display_board();
            printf("\n**** YOU WON ****\n\n");
        }
        else if (result == 2)
        {
            display_board();
            printf("\n**** Computer WON ****\n\n");
        }
    }
    if (play_count == 9 && result == 0)
    {
        display_board();
        printf("--- TIE!---\n");
    }
    game_menu();
}

int minimax (int depth, int alpha, int beta, bool isMax)
{
    int score = evaluate();
    if (score == 10)
        return score - depth;
    else if (score == -10)
        return score + depth;

    if (isBoardFull())
        return 0;

    if(isMax) // AI is Maximizer with 'O' sign
    {
        int best_score = -INF;
        for(int i = 0; i < SIZE; i++)
        {
            for(int j = 0; j < SIZE; j++)
            {
                if(play_board[i][j] != 'X' && play_board[i][j] != 'O')
                {
                    char board_position = play_board[i][j];
                    play_board[i][j] = 'O';
                    int score = minimax(depth + 1, alpha, beta, !isMax);
                    play_board[i][j] = board_position;

                    if(score > best_score) //max
                        best_score = score;
                    if (best_score > alpha) //max
                        alpha = best_score;
                    if (beta <= alpha)
                        return alpha;
                }
            }
        }
        return best_score;
    }
    else // human minimizer sign 'X'
    {
        int best_score = INF;
        for(int i = 0; i < SIZE; i++)
        {
            for(int j = 0; j < SIZE; j++)
            {
                if(play_board[i][j] != 'X' && play_board[i][j] != 'O')
                {
                    char board_position = play_board[i][j];
                    play_board[i][j] = 'X';
                    int score = minimax(depth + 1, alpha, beta, !isMax);
                    play_board[i][j] = board_position;

                    if(score < best_score) //min
                        best_score = score;
                    if(beta > best_score) //min
                        beta = best_score;
                    if(beta <= alpha)
                        return beta;
                }
            }
        }
        return best_score;
    }

}

int evaluate() //for minimax
{
    int sum_row = 0, sum_col = 0, sum_slash = 0, sum_backslash = 0;
    int X_win_Number = 3 * 88;
    int O_win_Number = 3 * 79;
    for (int i = 0; i < SIZE; i++)
    {
        sum_row = 0;
        sum_col = 0;
        for (int j = 0; j < SIZE; j++)
        {
            sum_row += play_board[i][j];
            sum_col += play_board[j][i];
            if (sum_row == X_win_Number || sum_col == X_win_Number)
                return -10; // X won
            if (sum_row == O_win_Number || sum_col == O_win_Number)
                return +10; // O won
        }

        sum_slash += play_board[i][i];
        sum_backslash += play_board[i][SIZE - i - 1];
        if (sum_slash == X_win_Number || sum_backslash == X_win_Number)
            return -10; // X won
        if (sum_slash == O_win_Number || sum_backslash == O_win_Number)
            return +10; // O won
    }
    return 0;
}

int check_win()
{
    int sum_row = 0, sum_col = 0, sum_slash = 0, sum_backslash = 0;
    int X_win_Number = 3 * 88;
    int O_win_Number = 3 * 79;
    for (int i = 0; i < SIZE; i++)
    {
        sum_row = 0;
        sum_col = 0;
        for (int j = 0; j < SIZE; j++)
        {
            sum_row += play_board[i][j];
            sum_col += play_board[j][i];
            if (sum_row == X_win_Number || sum_col == X_win_Number)
                return 1; // X won
            if (sum_row == O_win_Number || sum_col == O_win_Number)
                return 2; // O won
        }

        sum_slash += play_board[i][i];
        sum_backslash += play_board[i][SIZE - i - 1];
        if (sum_slash == X_win_Number || sum_backslash == X_win_Number)
            return 1; // X won
        if (sum_slash == O_win_Number || sum_backslash == O_win_Number)
            return 2; // O won
    }
    return 0;
}

bool isBoardFull()
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(play_board[i][j] == 49 + (i*SIZE) + j)
                return false;
        }
    }
    return true;
}

void reload_board()
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            play_board[i][j] = 49 + (i*SIZE) + j;
        }
    }
}

void display_board()
{
    system("clear");
    printf("\n");
    printf("\t     |     |     \n");
    for (int i = 0; i < SIZE; i++)
    {
        printf("\t");
        for (int j = 0; j < SIZE; j++)
        {
            printf("  %c  ", play_board[i][j]);
            if (j != 2)
                printf("|");
        }
        if (i != 2)
        {
            printf("\n\t_____|_____|_____");
            printf("\n\t     |     |     ");
        }
        printf("\n");
    }
    printf("\t     |     |     ");
    printf("\n");
}