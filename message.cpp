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

//Constructor that initializes the message content
message:: message(const string &input)
{
    message_content = input;
    remove_spaces();

    //Adding a full stop if there's not one at the end
    if (message_content.empty() || message_content.back() != '.')
    {
        message_content += '.';
    }
}

//Function to remove spaces from the message content
void message::remove_spaces()
{
    string clean_message;

    for (char c : message_content)
    {
        if (c != ' ')
        {
            clean_message += c;
        }
    }
    message_content = clean_message; //Updating the message content
}

//Returning the cleaned message 
string message::get_message_content() const
{
    return message_content;
}