#include <stdint.h>

#ifndef TIC_H
#define TIC_H

typedef struct
{
    char name[30];
} player;

const uint8_t SIZE = 3;
char play_board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};

void display_board();
void game_menu();
void two_player();
int check_win();
bool isBoardFull();
int evaluate();
int minimax (int depth, int alpha, int beta, bool isMax);
void reload_board();
void human_vs_ai();

#endif

