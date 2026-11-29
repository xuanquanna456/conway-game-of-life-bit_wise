#include<raylib.h>
#include "grid.hpp"
#include "config.hpp"
#include<iostream>

using namespace config;
using namespace std;


/*Bitwise version*/

/*

 Lưu ý quan trọng : !!!!!!!!!
 cột chạy từ 0 -> 63 từ trái sang -> nên dãy bit cũng phải chạy từ 0 -> 63 từ trái sang.



*/
uint64_t Grid::get_block_value(int row , int col){
    int index = row * uint_64_per_rows + (col/64);
    return bit_grid[index];
}
int Grid::bit_get_block(int row , int col){ // lay block
    int index = row * uint_64_per_rows + (col / 64);
    return index;
}

int Grid::bit_GetValue(int row , int col){ // lay bit
    int index = bit_get_block(row , col);
    int bit_pos = col % 64;

    return (bit_grid[index] >> bit_pos) &1ULL;
}

void Grid::bit_SetValue(int row , int col , int value){
    int index = bit_get_block(row , col);
    int bit_pos = col % 64;

    bit_grid[index] = (bit_grid[index] & ~(1ULL << bit_pos)) | ((uint64_t)value << bit_pos);
}

void Grid::bit_draw(){
    for (int c = 0 ; c < collums ; c++){
        DrawLine(c * cell_size , 0 , c * cell_size , rows * cell_size , grid_line);
    }

    for (int r = 0 ; r < rows ; r++){
        DrawLine(0 , r * cell_size , collums * cell_size , r * cell_size , grid_line);
    }

    for (int index = 0 ; index < rows * uint_64_per_rows ; index++){
        uint64_t value = bit_grid[index];
        while(value != 0){
            int bit_0_behind = __builtin_ctzll(value);
            if (value == 0) continue;
            int block_col = index % uint_64_per_rows; // lưu vị trí của khối trong hàng
            int block_row = index / uint_64_per_rows; // lưu hàng của khối.
            int base_col = block_col * 64;
            int live_col = base_col + bit_0_behind;
            Color color =  Color{0 , 255 , 0 , 255};
            DrawRectangle(live_col * cell_size , block_row * cell_size , cell_size - 1 , cell_size - 1, color);

            value &= (value - 1);
        }
    }
}

void Grid::full_adder(uint64_t a, uint64_t b , uint64_t c , uint64_t &sum , uint64_t &carry){
    uint64_t ab = a^b;
    sum = ab ^ c;
    carry = (a & b) | (c & ab);
}
void Grid::half_adder(uint64_t a , uint64_t b, uint64_t &sum , uint64_t &carry){
    sum = a ^ b;
    carry = a & b;
}

void Grid::bit_update(){
    int total_index = rows * uint_64_per_rows;
    for (int index = 0 ; index < total_index ; index++){
        int col_block = (index % uint_64_per_rows);
        int current_start = index - col_block; // vị trí của phần tử đầu tiên trong hàng.

        int above_start = (current_start - uint_64_per_rows + total_index) % total_index; // vị trí của ptu đầu tiên trong hàng trên
        int below_start = (current_start + uint_64_per_rows + total_index) % total_index; // vị trí của phần tử đầu tiên trong hàng dưới

        

        int left_block = (col_block - 1 + uint_64_per_rows) % uint_64_per_rows;
        int right_block = (col_block + 1 + uint_64_per_rows) % uint_64_per_rows;

        int left_shift = (col_block == 0 ? last_bit : 63);
        int right_shift = (col_block == uint_64_per_rows - 1 ? last_bit : 63);

        uint64_t cur_left_block = bit_grid[current_start + left_block];
        uint64_t cur_mid_block = bit_grid[current_start + col_block];
        uint64_t cur_right_block = bit_grid[current_start + right_block];

        uint64_t above_mid_block = bit_grid[above_start + col_block];
        uint64_t above_left_block = bit_grid[above_start + left_block];
        uint64_t above_right_block = bit_grid[above_start + right_block];

        uint64_t below_mid_block = bit_grid[below_start + col_block];
        uint64_t below_right_block = bit_grid[below_start + right_block];
        uint64_t below_left_block = bit_grid[below_start + left_block];


        // current_mid
        // above_mid
        // below_mid
        uint64_t up_left       = (above_mid_block << 1) | (above_left_block  >> left_shift);
        uint64_t up_right      = (above_mid_block >> 1) | (above_right_block << right_shift);
        uint64_t current_left  = (cur_mid_block   << 1) | (cur_left_block    >> left_shift);
        uint64_t current_right = (cur_mid_block   >> 1) | (cur_right_block   << right_shift);
        uint64_t below_left    = (below_mid_block << 1) | (below_left_block  >> left_shift);
        uint64_t below_right   = (below_mid_block >> 1) | (below_right_block << right_shift);

        uint64_t s0, s1, s2, s3;
        uint64_t c0, c1, c2, c3;
        uint64_t d0, d1, b0, b1;

  

        full_adder(above_mid_block , below_mid_block , up_left , s0 , c0);
        full_adder(up_right , current_left , current_right , s1 , c1);
        half_adder(below_left , below_right , s2 , c2);

        full_adder(s0 , s1 , s2 , b0 , c3);
        full_adder(c0 , c1 , c2 , s3 , d0);
        half_adder(s3 , c3 , b1 , d1);

        uint64_t next = (~d0) & (~d1) & b1 & (b0 | cur_mid_block);

        if (col_block == uint_64_per_rows - 1){
            next &= mask;
        }

        cout << next << '\n';


        bit_state[index] = next;
    }
    swap(bit_grid , bit_state);
}



/*Old version*/


void Grid::Draw()
{
    for (int i = 0 ; i < rows ; i++){
        for (int j = 0 ; j < collums ; j++){
            // cout << cells[i][j] << '\n';
            Color color = (cells[i][j] == 1) ? Color{0 , 255 , 0 , 255} : Color{55 , 55 , 55 , 255};
            DrawRectangle(j * cell_size , i * cell_size , cell_size - 1 , cell_size - 1 , color);
        }
    }
}
bool Grid::check(int row , int col){
    return (row >= 0 && row < rows && col >= 0 && col < collums);
}

void Grid::SetValue(int row , int col , int value)
{
    if (check(row , col)){
        cells[row][col] = value;
    }   

}

int Grid::GetValue(int row , int col){
    if (check(row , col)){
        return cells[row][col];
    }
    return 0;
}

int Grid::CountLiveNeighbour(int row , int col){
    int count = 0;
    for (int i = 0 ; i < 8 ; i++){
        int new_row = (row + d_row[i] + rows) % rows;
        int new_col = (col + d_col[i] + collums) % collums;
        count += GetValue(new_row , new_col);
    }
    return count;
}
bool Grid::check_state(int row , int col){
    int LiveNeighbour = CountLiveNeighbour(row , col);
    if (cells[row][col] == 1){
        return (LiveNeighbour == 2 || LiveNeighbour == 3);
    }
    else{
        return (LiveNeighbour == 3);
    }
    return 0;
}

void Grid::Update(){
    for (int i = 0 ; i < rows ;i++){
        for (int j = 0 ; j < collums ; j++){
            state[i][j] = check_state(i , j);
        }
    }

    for (int i = 0 ; i < rows ; i++){
        for (int j = 0 ; j < collums ; j++){
            cells[i][j] = state[i][j];
        }
    }
}

void Grid::Fill_Random(){
    for (int i = 0 ; i < rows ; i++){
        for (int j = 0 ; j < collums ; j++){
            int value = GetRandomValue(0 , 4);
            cells[i][j] = (value == 4) ? 1 : 0;
        }
    }
}

void Grid::Update_direction(int d_row1 , int d_col1){
    for (int i = 0 ; i < rows ; i++){
        for (int j = 0 ; j < collums ; j++){
            int new_row = (i + d_row1 + rows) % rows;
            int new_col = (j + d_col1 + collums) % collums;
            state[new_row][new_col] = cells[i][j];
        }
    }

    for (int i = 0 ; i < rows ; i++){
        for (int j = 0 ; j < collums ; j++){
            cells[i][j] = state[i][j];
        }
    }
}