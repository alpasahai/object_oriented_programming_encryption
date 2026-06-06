#ifndef DIAMOND_GRID_HPP
#define DIAMOND_GRID_HPP

#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <sstream>

using namespace std;

//Class that manages the grid and diamond shape
class diamond_grid
{
    private:
    int size;
    vector<vector<char>> grid;

    public:
    diamond_grid(int size);
    char get_cell(int row, int column) const;
    void fill_grid(const string &message);
    void fill_random();
    void fill_column_major(const string &message);
    string read_column_major() const;
    bool is_diamond_cell(int row, int col) const;
    string read_diamond_order(int length) const;
    int diamond_cell_count() const; 
    static int grid_size_calculations(int message_length);
    void display_grid() const;
};

#endif