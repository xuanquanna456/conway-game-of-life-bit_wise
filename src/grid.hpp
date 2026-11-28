#pragma once
#include<vector>
#include<cstdint>
#include "config.hpp"


using namespace std;

class Grid{
    public:
        Grid(int width , int height , int cell_size)
            : rows(height / cell_size) 
            , collums(width / cell_size) 
            , cell_size(cell_size) , cells(rows, vector<int> (collums , 0))
            , state(rows , vector<int> (collums , 0))
            , uint_64_per_rows(collums / 64 + (collums % 64 == 0 ? 0 : 1))
            , bit_grid(uint_64_per_rows * rows , 0ULL )
            , bit_state(uint_64_per_rows * rows , 0ULL) {}
        // vector<int> (a , 0) {0 , 0 , 0 ... 0 (a phần tử 0 được khởi tạo vào vector)}
        void Draw();
        bool check(int row , int col);
        void SetValue(int row , int col , int value);
        int GetValue(int row , int col);
        int CountLiveNeighbour(int row , int col);
        bool check_state(int row , int col);
        void Update();
        void Fill_Random();
        void Update_direction(int d_row1 , int d_col1);


        int bit_GetValue(int row , int col);
        void bit_SetValue(int row , int col , int value);
        int bit_get_block(int row , int col);
        void bit_draw();
        void bit_update();
    private:
        int rows;
        int collums;
        int cell_size;
        vector<vector<int>> cells;
        vector<vector<int>> state;
        int uint_64_per_rows;
        vector<uint64_t> bit_grid;
        vector<uint64_t> bit_state;

};