#ifndef MENU_HPP
#define MENU_HPP

#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <sstream>

using namespace std;

class menu 
{
public:
    void display_main_menu();
    void encryption_menu();
    void decryption_menu();
    void encryption_grid_menu(const string &message, int rounds);
    void encryption_round_menu(const string &message, int rounds);
    void decryption_round_menu(const string &encrypted_message, int grid_size, int rounds, int original_length);
};

#endif