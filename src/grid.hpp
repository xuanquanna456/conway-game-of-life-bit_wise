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
            , last_bit(collums % 64 == 0 ? 63 : (collums % 64 - 1))
            , mask(collums % 64 == 0 ? ~0ULL : ((1ULL << (collums % 64)) - 1))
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
        uint64_t get_block_value(int row , int col);
        void bit_draw();
        void bit_update();
        void full_adder(uint64_t a , uint64_t b , uint64_t c , uint64_t &sum , uint64_t &carry);
        void half_adder(uint64_t a , uint64_t b , uint64_t &sum , uint64_t &carry);

    private:
        int rows;
        int collums;
        int cell_size;
        vector<vector<int>> cells;
        vector<vector<int>> state;
        int uint_64_per_rows;
        int last_bit; // vị trí hợp lệ cuối cùng ở block cuối hàng (VD 32 cột -> 31 , 64 cột -> 63)
        uint64_t mask; // dùng để xoá ô sống ở ngoài màn hình tránh làm sai kết quả.
        vector<uint64_t> bit_grid;
        vector<uint64_t> bit_state;


};