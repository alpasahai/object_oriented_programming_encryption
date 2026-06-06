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

void menu::display_main_menu() 
{
    cout << "Welcome to the Diamond Encryption Program!" << endl;
    int user_choice;

    //Main menu loop
    do 
    {
        cout << "\n*******************************\n";
        cout << "* Menu - Level 1              *\n";
        cout << "* Select an option:           *\n";
        cout << "* 1. Encrypt a message        *\n";
        cout << "* 2. Decrypt a message        *\n";
        cout << "* 3. Quit                     *\n";
        cout << "*******************************\n";

        //Error handling for user input
        while (true) 
        {
            cout << "Choice: ";
            string line;
            getline(cin, line);
            stringstream ss(line); //This is to ensure that there's no empty space
            if (line.empty() || !(ss >> user_choice)) 
            {
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            if (user_choice < 1 || user_choice > 3) 
            {
                cout << "Choice out of range. Try again.\n";
                continue;
            }
            break;
        }

        switch (user_choice) 
        {
            case 1:
                encryption_menu();
                break;
            case 2:
                decryption_menu();
                break;
            case 3:
                cout << "You have quit - Goodbye!\n";
                break;
            default:
                cout << "INVALID CHOICE - RETRY\n";
        }
    } while (user_choice != 3);
}

void menu::encryption_menu() 
{
    //Variables
    string users_input;
    int rounds = 1;
    int encryption_choice;
    
    do 
    {
        cout << "\n***************************************\n";
        cout << "* Menu - Level 2: Encryption          *\n";
        cout << "* 1. Enter a message                  *\n";
        cout << "* 2. One-round encryption             *\n";
        cout << "* 3. Multi-round encryption *\n";
        cout << "* 4. Back                             *\n";
        cout << "***************************************\n";

        //Error handling for user input
        while (true) 
        {
            cout << "Choice: ";
            string line;
            getline(cin, line);
            stringstream ss(line); //This is to ensure that there's no empty space
            if (line.empty() || !(ss >> encryption_choice)) 
            {
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            if (encryption_choice < 1 || encryption_choice > 4) 
            {
                cout << "Choice out of range. Try again.\n";
                continue;
            }
            break;
        }
        
        switch (encryption_choice) 
        {
            case 1:
            //Error handling for user input - ensuring non-empty input
                while (true) 
                {
                    cout << "Enter your message: ";
                    getline(cin >> ws, users_input);
                    if (users_input.empty()) 
                    {
                        cout << "Input cannot be empty. Please try again.\n";
                        continue;
                    }
                    break;
                }
                break;
            case 2: //Only one round of encryption
                if (users_input.empty())
                {
                    cout << "Please enter your message first.\n";
                    break;
                }
                encryption_grid_menu(users_input, 1);
                break;
            case 3: //Multi-rounds of encryption
                if (users_input.empty()) 
                {
                    cout << "Please enter your message first.\n";
                    break;
                }
                //Error handling for rounds input
                while (true) 
                {
                    cout << "Enter number of rounds: ";
                    string line;
                    getline(cin, line);
                    stringstream ss(line);
                    if (line.empty() || !(ss >> rounds) || rounds < 1 || rounds > 10) 
                    {
                        cout << "Invalid input. Please enter a number between 1 and 10.\n";
                        continue;
                    }
                    break;
                }
                encryption_round_menu(users_input, rounds);
                break;
            case 4:
                break;
            default:
                cout << "INVALID CHOICE - RETRY\n";
        }
    } while (encryption_choice != 4);
}

void menu::encryption_grid_menu(const string &msg, int rounds) //Changed to msg to prevent shadowing
{
    //Variables
    int grid_choice;
    int grid_size;
    string cleaned_message = message(msg).get_message_content();
    
    do 
    {
        cout << "\n***************************************\n";
        cout << "* Menu - Level 3: Encryption          *\n";
        cout << "* 1. Enter a grid size                *\n";
        cout << "* 2. Automatic grid size              *\n";
        cout << "* 3. Print the grid and encoded msg   *\n";
        cout << "* 4. Back                             *\n";
        cout << "***************************************\n";

        //Error handling for user input
        while (true) 
        {
            cout << "Choice: ";
            string line;
            getline(cin, line);
            stringstream ss(line); //This is to ensure that there's no empty space
            if (line.empty() || !(ss >> grid_choice)) 
            {
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            if (grid_choice < 1 || grid_choice > 4) 
            {
                cout << "Choice out of range. Try again.\n";
                continue;
            }
            break;
        }
        
        switch (grid_choice) 
        {
            case 1: //Users decides grid size
                while (true) 
                {
                    cout << "Enter grid size: ";
                    string line;
                    getline(cin, line);
                    stringstream ss(line);
                    if (line.empty() || !(ss >> grid_size) || grid_size < 3 || grid_size % 2 == 0) 
                    {
                        cout << "INVALID GRID SIZE. Please enter an odd number >= 3.\n";
                        continue;
                    }
                    break;
                }
                break;
            case 2: //Automatic grid size
                grid_size = diamond_grid::grid_size_calculations(cleaned_message.size());
                cout << "Auto-selected grid size: " << grid_size << "x" << grid_size << endl;
                break;
            case 3:
                while (true) 
                {
                    cout << "Enter grid size: ";
                    string line;
                    getline(cin, line);
                    stringstream ss(line);
                    if (line.empty() || !(ss >> grid_size) || grid_size < 3 || grid_size % 2 == 0) 
                    {
                        cout << "INVALID GRID SIZE. Please enter an odd number >= 3.\n";
                        continue;
                    }
                    break;
                }
                {
                    encryption encrypt(rounds);
                    string encrypted = encrypt.multi_round_encrypt(cleaned_message, grid_size);
                    cout << "Encrypted message: " << encrypted << endl;
                }
                break;
            case 4:
                break;
            default:
                cout << "INVALID CHOICE - TRY AGAIN\n";
        }
    } while (grid_choice != 4);
}

void menu::encryption_round_menu(const string &msg, int rounds) 
{
    //Variables
    int round_choice;
    int grid_size;
    string cleaned_message = message(msg).get_message_content();

    do 
    {
        cout << "\n***************************************\n";
        cout << "* Menu - Level 3: Encryption          *\n";
        cout << "* 1. Enter the round number           *\n";
        cout << "* 2. For each round, print grid/msg   *\n";
        cout << "* 3. Back                             *\n";
        cout << "***************************************\n";

        //Error handling for user input
        while (true) 
        {
            cout << "Choice: ";
            string line;
            getline(cin, line);
            stringstream ss(line); //This is to ensure that there's no empty space
            if (line.empty() || !(ss >> round_choice)) 
            {
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            if (round_choice < 1 || round_choice > 3) 
            {
                cout << "Choice out of range. Try again.\n";
                continue;
            }
            break;
        }
        
        switch (round_choice) 
        {
            case 1:
                //Error handling for rounds input
                while (true) 
                {
                    cout << "Enter number of rounds: ";
                    string line;
                    getline(cin, line);
                    stringstream ss(line);
                    if (line.empty() || !(ss >> rounds) || rounds < 1 || rounds > 10) 
                    {
                        cout << "Invalid input. Please enter a number between 1 and 10.\n";
                        continue;
                    }
                    break;
                }
                break;
            case 2:
                grid_size = diamond_grid::grid_size_calculations(cleaned_message.size());
                {
                    string temp = cleaned_message;
                    for (int i = 0; i < rounds; i++) 
                    {
                        encryption enc(1);
                        temp = enc.multi_round_encrypt(temp, grid_size);
                        cout << "Round " << i+1 << " grid/message:\n";
                        cout << temp << endl;
                    }
                }
                break;
            case 3:
                break;
            default:
                cout << "INVALID CHOICE - TRY AGAIN\n";
        }
    } while (round_choice != 3);
}

void menu::decryption_menu() 
{
    string encrypted;
    int rounds = 1;
    int grid_size = 0;
    int original_length = 0;
    int decrypt_choice;
    do 
    {
        cout << "\n***************************************\n";
        cout << "* Menu - Level 2: Decryption          *\n";
        cout << "* 1. Enter a message                  *\n";
        cout << "* 2. Enter the round number           *\n";
        cout << "* 3. For each round, print grid/msg   *\n";
        cout << "* 4. Back                             *\n";
        cout << "***************************************\n";

        //Error handling for user input
        while (true) 
        {
            cout << "Choice: ";
            string line;
            getline(cin, line);
            stringstream ss(line); //This is to ensure that there's no empty space
            if (line.empty() || !(ss >> decrypt_choice)) 
            {
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            if (decrypt_choice < 1 || decrypt_choice > 4) 
            {
                cout << "Choice out of range. Try again.\n";
                continue;
            }
            break;
        }

        switch (decrypt_choice) 
        {
            case 1:
                cout << "Enter the encrypted message: ";
                getline(cin >> ws, encrypted);
                //Error handling for empty input   
                if (encrypted.empty()) 
                {
                    cout << "Input cannot be empty. Please try again.\n";
                    continue;
                }
                while (true) 
                {
                    cout << "Enter the original message length: ";
                    cin >> original_length;
                    if (cin.fail() || original_length <= 0) 
                    {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Invalid input. Please enter a positive number.\n";
                        continue;
                    }
                    cin.ignore(10000, '\n');
                    break;
                }
                break;
            case 2:
                while (true) 
                {
                    cout << "Enter number of rounds: ";
                    string line;
                    getline(cin, line);
                    stringstream ss(line);
                    if (line.empty() || !(ss >> rounds) || rounds < 1 || rounds > 10) 
                    {
                        cout << "Invalid input. Please enter a number between 1 and 10.\n";
                        continue;
                    }
                    break;
                }
                break;
            case 3:
                if (encrypted.empty() || original_length <= 0 || rounds <= 0) 
                {
                    cout << "Please enter all required decryption parameters!\n";
                    break;
                }   
                while (true) 
                {
                    cout << "Enter grid size: ";
                    string line;
                    getline(cin, line);
                    stringstream ss(line);
                    if (line.empty() || !(ss >> grid_size) || grid_size < 3 || grid_size % 2 == 0) 
                    {
                        cout << "INVALID GRID SIZE. Please enter an odd number >= 3.\n";
                        continue;
                    }
                    break;
                }
                {
                    encryption enc(rounds);
                    string temp = enc.multi_round_decrypt(encrypted, grid_size, original_length);
                    cout << "Decrypted message: " << temp << endl;
                }
                break;
            case 4:
                break;
            default:
                cout << "INVALID CHOICE - TRY AGAIN.\n";
        }
    } while (decrypt_choice != 4);
}