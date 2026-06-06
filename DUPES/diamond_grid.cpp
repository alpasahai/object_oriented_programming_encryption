#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <sstream>

#include "menu.hpp"
#include "diamond_grid.hpp"
#include "message.hpp"
#include "encryption.hpp"

using namespace std;

//Constructor that intialises the grid
diamond_grid::diamond_grid(int size) : size(size), grid(size, vector<char>(size, ' ')) {}

//Getter for the grid cell
char diamond_grid::get_cell(int row, int column) const
{
    return grid[row][column];
}

int diamond_grid::diamond_cell_count() const {
    int n = size;
    int middle = n / 2;
    int count = 0;
    for (int layer = 0; layer <= middle; layer++) {
        // Top left to top
        int row = middle;
        int column = layer;
        while(row >= layer && column <= middle) {
            count++;
            row--;
            column++;
        }
        // Top of top right
        row = layer + 1;
        column = middle + 1;
        while(row <= middle && column <= n - layer - 1) {
            count++;
            row++;
            column++;
        }
        // Bottom right to bottom
        row = middle + 1;
        column = n - layer - 2;
        while(row <= n - layer - 1 && column >= middle) {
            count++;
            row++;
            column--;
        }
        // Bottom to bottom left
        row = n - layer - 2;
        column = middle - 1;
        while (row >= middle + 1 && column >= layer) {
            count++;
            row--;
            column--;
        }
    }
    return count;
}

void diamond_grid::fill_grid(const string &message)
{
    int n = size;
    int middle = n/2;
    int index = 0;

    // Clear grid
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            grid[i][j] = ' ';

    int diamond_cells = diamond_cell_count();

    // Fill diamond pattern with first diamond_cells characters
    for (int layer = 0; layer <= middle && index < diamond_cells; layer++)
    {
        int row = middle;
        int column = layer;
        while(row >= layer && column <= middle && index < diamond_cells)
        {
            grid[row][column] = message[index++];
            row--;
            column++;
        }
        row = layer + 1;
        column = middle + 1;
        while(row <= middle && column <= n - layer - 1 && index < diamond_cells)
        {
            grid[row][column] = message[index++];
            row++;
            column++;
        }
        row = middle + 1;
        column = n - layer - 2;
        while(row <= n - layer - 1 && column >= middle && index < diamond_cells)
        {
            grid[row][column] = message[index++];
            row++;
            column--;
        }
        row = n - layer - 2;
        column = middle - 1;
        while (row >= middle + 1 && column >= layer && index < diamond_cells)
        {
            grid[row][column] = message[index++];
            row--;
            column--;
        }
    }

    // Fill the rest of the grid (non-diamond cells) with the remaining input, in row-major order
    int flat_index = diamond_cells;
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            if (grid[i][j] == ' ' && flat_index < message.size())
                grid[i][j] = message[flat_index++];
}

//Filling the remaining cells
void diamond_grid::fill_random()
{
    //Used for generating random letters
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, 25);

    for(int i = 0;  i < size; i++)
    {
        for(int j = 0; j < size; j++)
        {
            if(grid[i][j] == ' ')
            {
                grid[i][j] = 'A' + dis(gen);
            } 
        }
    }
}

//Fills the grid column-by-column with given string
void diamond_grid::fill_column_major(const string &message)
{
    // Clear the grid first
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            grid[i][j] = ' ';
        }
    }

    int index = 0;
    for (int j = 0; j < size; j++)
    {
        for (int i = 0; i < size; i++)
        {
            if(index < message.size())
            {
                grid[i][j] = message[index++];
            }
        }
    }
}

//Reading the grid column-wise
string diamond_grid::read_column_major() const
{
    string result;
    for (int j = 0; j < size; j++)
    {
        for(int i = 0; i < size; i++)
        {
            result += grid[i][j];
        }
    }
    return result;
}

bool diamond_grid::is_diamond_cell(int row, int col) const
{
    int n = size;
    int middle = n / 2;
    int d = abs(row - middle) + abs(col - middle);
    return d <= middle;
}

string diamond_grid::read_diamond_order(int length) const
{
    string result;
    int n = size;
    int middle = n / 2;
    int diamond_cells = diamond_cell_count();
    int count = 0;

    // 1. Read diamond pattern first
    for (int layer = 0; layer <= middle && count < diamond_cells; layer++)
    {
        int row = middle;
        int column = layer;
        while (row >= layer && column <= middle && count < diamond_cells)
        {
            result += grid[row][column];
            row--;
            column++;
            count++;
        }
        row = layer + 1;
        column = middle + 1;
        while (row <= middle && column <= n - layer - 1 && count < diamond_cells)
        {
            result += grid[row][column];
            row++;
            column++;
            count++;
        }
        row = middle + 1;
        column = n - layer - 2;
        while (row <= n - layer - 1 && column >= middle && count < diamond_cells)
        {
            result += grid[row][column];
            row++;
            column--;
            count++;
        }
        row = n - layer - 2;
        column = middle - 1;
        while (row >= middle + 1 && column >= layer && count < diamond_cells)
        {
            result += grid[row][column];
            row--;
            column--;
            count++;
        }
    }

    // 2. Then read non-diamond cells in row-major order
    for (int i = 0; i < size && result.size() < length; i++)
        for (int j = 0; j < size && result.size() < length; j++)
            if (!is_diamond_cell(i, j))
                result += grid[i][j];

    // If length < grid size, trim result
    if (result.size() > length)
        result.resize(length);

    return result;
}

//Calculating the grid size based on the message length
int diamond_grid::grid_size_calculations(int message_length) //was static int
{
    int size = 3; //Minimum size
    while (size * size / 2 + 1 < message_length)
    {
        size += 2; //Increase by 2 to keep it odd
    }
    return size;
}

//Displaying the grid
void diamond_grid::display_grid() const
{
    //Aesthetically pleasing output
    cout << " +" << string(size * 4 - 1, '-') << "+ " << endl;

    for (int i = 0; i < size; i++)
    {
        //cout << i << " |";
        for (int j = 0; j < size; j++)
        {
            cout << " " << grid[i][j] << " |";
        }
        cout << endl;

        //Print row separator
        cout << " +" << string(size * 4 - 1, '-') << "+ " << endl;
    }
}
