#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Member.h"

class Library
{
private:
    Book books[100];
    Member members[100];

    int totalBooks;
    int totalMembers;

public:
    Library();

    // File Handling
    void loadData();
    void saveData();

    // Book Management
    void addBook();
    void displayBooks();
    void searchBook();
    void issueBook();
    void returnBook();
    void updateBook();
    void deleteBook();

    // Member Management
    void addMember();
    void displayMembers();
    void searchMember();

    // Statistics
    void showStatistics();

    // Menu
    void menu();
};

#endif