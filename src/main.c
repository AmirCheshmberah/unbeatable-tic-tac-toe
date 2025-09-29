#include <stdio.h>
#include "raylib.h"
#include "tic.h"

const int screenWidth = 1000;
const int screenHeight = 1000;

int main(void)
{
    game_menu();
    InitWindow(screenWidth, screenHeight, "tic tac toe");
    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("One Player (Play with Computer)", 100, 200, 50, WHITE);
        DrawText("Two Player", 100, 400, 50, WHITE);
        DrawText("Exit", 100, 600, 50, WHITE);
        Vector2 mouse_position = GetMousePosition();
        DrawCircleV(mouse_position, 33, RED);
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) 
        && mouse_position.x >= 100 && mouse_position.x <= 900
        && mouse_position.y >= 200 && mouse_position.y <= 399)
        {
            for(int i = 0; i < 3; i++)
            {
                for(int j = 0; j < 3; j++)
                {
                    DrawRectangleLines(i * screenWidth / 3 , j * screenHeight / 3,screenWidth / 3, screenHeight / 3, WHITE);
                }
            }
        }
        EndDrawing();
    }
}