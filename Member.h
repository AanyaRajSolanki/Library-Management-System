#ifndef MEMBER_H
#define MEMBER_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Member
{
public:
    int id;
    string name;
    string email;
    string phone;

    Member()
    {
        id = 0;
        name = "";
        email = "";
        phone = "";
    }

    void saveToFile(ofstream &out);
    void readFromFile(ifstream &in);
};

#endif