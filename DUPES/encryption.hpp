#ifndef ENCRYPTION_HPP
#define ENCRYPTION_HPP

#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <sstream>

using namespace std;

//Class that handles the encryption, decryption and the multirounds of logic
class encryption
{
    private:
    int rounds;

    public:
    encryption(int rounds);
    string encrypt_message(const string &message, int grid_size);
    string decrypt_message(const string &encrypted_message, int grid_size, int original_length);
    string multi_round_encrypt(const string &message, int grid_size);
    string multi_round_decrypt(const string &encrypted_message, int grid_size, int original_length);
};

#endif