#include "Book.h"

void Book::saveToFile(ofstream &out)
{
    out << id << endl;
    out << name << endl;
    out << author << endl;
    out << category << endl;
    out << issued << endl;
    out << issuedTo << endl;
}

void Book::readFromFile(ifstream &in)
{
    in >> id;
    in.ignore();

    getline(in, name);
    getline(in, author);
    getline(in, category);

    in >> issued;
    in.ignore();

    getline(in, issuedTo);
}