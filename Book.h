#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Book
{
public:
    int id;
    string name;
    string author;
    string category;
    bool issued;
    string issuedTo;

    Book()
    {
        id = 0;
        name = "";
        author = "";
        category = "";
        issued = false;
        issuedTo = "None";
    }

    void saveToFile(ofstream &out);
    void readFromFile(ifstream &in);
};

#endif