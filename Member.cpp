#include "Member.h"

void Member::saveToFile(ofstream &out)
{
    out << id << endl;
    out << name << endl;
    out << email << endl;
    out << phone << endl;
}

void Member::readFromFile(ifstream &in)
{
    in >> id;
    in.ignore();

    getline(in, name);
    getline(in, email);
    getline(in, phone);
}