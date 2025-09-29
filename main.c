#include "raylib.h"

typedef enum GameScreen {menu, vsAI, vsPlayer, exit} GameScreen;
GameScreen currentScreen = menu;

const int SIZE = 3;
const int screenWidth = 1000;
const int screenHeight = 1000;

void display_board();
int main(void)
{
    InitWindow(screenWidth, screenHeight, "tic tac toe");
    while(!WindowShouldClose())
    {
        Vector2 mousePosition = GetMousePosition();
        switch (currentScreen)
        {
        case menu:
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) //player vs AI
            && mousePosition.x >= 80 && mousePosition.x <= 920
            && mousePosition.y >= 400 && mousePosition.y <= 450)
            {
                currentScreen = vsAI;
            }
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) //player vs player
            && mousePosition.x >= 350 && mousePosition.x <= 650
            && mousePosition.y >= 600 && mousePosition.y <= 650)
            {
                currentScreen = vsPlayer;
            }
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) //EXIT
            && mousePosition.x >= 420 && mousePosition.x <= 550
            && mousePosition.y >= 900 && mousePosition.y <= 950)
            {
                CloseWindow();
            }
            break;
        case vsAI:

            break;
        default:
            break;
        }
        BeginDrawing();
        ClearBackground(BLACK);
        switch (currentScreen)
        {
        case menu:
            // DrawCircleV(mousePosition, 33, RED);
            DrawText("TIC-TAC-TOE", 130, 100, 100, WHITE);
            DrawText("One Player (Play with Computer)", 80, 400, 50, WHITE);
            DrawText("Two Player", 350, 600, 50, WHITE);
            DrawText("EXIT", 420, 900, 50, WHITE);
            break;
        case vsAI:
            display_board();
            break;
        case vsPlayer:
            DrawText("AI", 10, 10, 50, WHITE);
            break;
        default:
            break;
        }
        EndDrawing();
    }
}
void display_board()
{
    const int cell_size = 300;
    const int offset_x = (screenWidth - cell_size * SIZE) / 2;
    const int offset_y = (screenHeight - cell_size * SIZE) / 2;
    int position_x = 0, position_y = 0;
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            position_x = offset_x + i * cell_size;
            position_y = offset_y + j * cell_size;
            DrawRectangleLines(position_x, position_y, cell_size, cell_size, WHITE);
        }
    }
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        Vector2 mousePosition = GetMousePosition();
        if(mousePosition.x > position_x
        && mousePosition.x < position_x + cell_size
        && mousePosition.y > position_y
        && mousePosition.y < position_y + cell_size) 
        {
            DrawCircleV(mousePosition, 33, RED);
        }
    }
}