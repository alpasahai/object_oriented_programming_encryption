#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <sstream>

using namespace std;

//Class that handles the input cleaning and message prep
class message
{
    private:
    string message_content;

    public:
    message(const string &input);
    void remove_spaces();
    string get_message_content() const;
};

#endif