#include<raylib.h>
#include<iostream>
#include "config.hpp"
#include "grid.hpp"
#include "simulation.hpp"

using namespace std;

using namespace config;

int main(){
    int window_width = (SCREEN_WIDTH + cell_size - 1) / cell_size * cell_size; 
    int window_height = (SCREEN_HEIGHT + cell_size - 1) / cell_size * cell_size;

    // làm tròn lên bội gần nhất của kích thước tránh vẽ không khớp

    InitWindow(window_width, window_height , "Game of life");
    SetTargetFPS(20);
    // Grid grid = Grid(SCREEN_WIDTH , SCREEN_HEIGHT , cell_size);
    Simulation simulation(window_width , window_height , cell_size);


    while(!WindowShouldClose()){
        // 1. Event Handling
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            Vector2 position = GetMousePosition();
            int row = position.y /cell_size;
            int col = position.x / cell_size;
            simulation.SetCellValue(row , col , !simulation.GetCellvalue(row , col));
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
            Vector2 position = GetMousePosition();
            cout << simulation.GetBlockValue(position.y / cell_size , position.x / cell_size) << '\n';
        }
        if (IsKeyPressed(KEY_ENTER)){
            // Start simulation
            simulation.Start();
        }
        if (IsKeyPressed(KEY_BACKSPACE)){
            simulation.Stop();
        }
        if (IsKeyPressed(KEY_UP)){
            simulation.Update_direction(-1 , 0);
        }
        if (IsKeyPressed(KEY_DOWN)){
            simulation.Update_direction(1 , 0);
        }
        if (IsKeyPressed(KEY_RIGHT)){
            simulation.Update_direction(0 , 1);
        }
        if (IsKeyPressed(KEY_LEFT)){
            simulation.Update_direction(0 , -1);
        }
        if (IsKeyPressed(KEY_F)){
            simulation.Fill_Random();
        }
        // 2. Updating State
        simulation.Update();

        // 3. Drawing
        BeginDrawing();
        ClearBackground(grey);
        simulation.Draw();
        EndDrawing();
    }

    CloseWindow();
}