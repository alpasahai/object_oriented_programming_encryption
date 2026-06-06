#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <sstream>

//To make the code tider and easier to read
#include "menu.hpp"
#include "diamond_grid.hpp"
#include "message.hpp"
#include "encryption.hpp"

using namespace std;

int main()
{
    menu main_menu;
    main_menu.display_main_menu();

}

//Compile:
//g++ week11.cpp menu.cpp message.cpp diamond_grid.cpp encryption.cpp -o diamond_cipher

//Run:
//.\diamond_cipher.exe


