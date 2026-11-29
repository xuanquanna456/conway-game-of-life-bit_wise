#include "simulation.hpp"

void Simulation::Draw(){
    // grid.Draw();
    grid.bit_draw();
}

void Simulation::SetCellValue(int row , int col , int value){
    grid.bit_SetValue(row , col , value);
}

int Simulation::GetCellvalue(int row , int col){
    return grid.bit_GetValue(row , col);
}
uint64_t Simulation::GetBlockValue(int row , int col){
    return grid.get_block_value(row , col);
}

int Simulation::countLiveNeighbours(int row , int col){
    return grid.CountLiveNeighbour(row , col);
}

void Simulation::Update(){
    if (is_running) grid.bit_update();
}

void Simulation::Fill_Random(){
    grid.Fill_Random();
}

void Simulation::Update_direction(int d_row1 , int d_col1){
    grid.Update_direction(d_row1 , d_col1);
}
