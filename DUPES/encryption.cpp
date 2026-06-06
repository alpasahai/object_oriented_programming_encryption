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

//Constructor that initializes the number of rounds
encryption::encryption(int rounds) : rounds(rounds) {}

//Encrypts the message
string encryption::encrypt_message(const string &message, int grid_size)
{
    diamond_grid grid(grid_size);
    grid.fill_grid(message);
    // Only call fill_random if message.size() < grid_size * grid_size
    if (message.size() < grid_size * grid_size)
    {
        grid.fill_random();
    }
    cout << "Encryption Grid: " << endl;
    grid.display_grid();
    return grid.read_column_major();
}

//Decrypts the message - this will the reverse of the encryption
string encryption::decrypt_message(const string &encrypted_message, int grid_size, int length)
{
    //This will fill the grid with the encrypted message (col by col)
    //and then the message will be read in a diamond pattern

    diamond_grid grid(grid_size);
    grid.fill_column_major(encrypted_message);
    return grid.read_diamond_order(length);

}

string encryption::multi_round_encrypt(const string &message, int grid_size)
{
    string temp = message;
    for (int i = 0; i < rounds; i++)
    {
        temp = encrypt_message(temp, grid_size);
    }
    return temp;
}

string encryption::multi_round_decrypt(const string &encrypted_message, int grid_size, int original_length)
{
    string temp = encrypted_message;
    for (int i = 0; i < rounds; i++)
    {
        //For all but the last round, use the full grid length
        int length = (i == rounds - 1) ? original_length : grid_size * grid_size;
        temp = decrypt_message(temp, grid_size, length);
    }
    return temp;
}
