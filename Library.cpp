#include "Library.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

// Constructor
Library::Library()
{
    total = 0;
}

// Load Data
void Library::loadData()
{
    ifstream inFile("library_data.txt");

    if(inFile)
    {
        while(inFile.peek() != EOF)
        {
            books[total].readFromFile(inFile);

            if(inFile)
                total++;
        }

        inFile.close();
    }
}

// Save Data
void Library::saveData()
{
    ofstream outFile("library_data.txt");

    for(int i = 0; i < total; i++)
    {
        books[i].saveToFile(outFile);
    }

    outFile.close();
}

// Add Book
void Library::addBook()
{
    if(total >= 100)
    {
        cout << "\nLibrary Full!";
        return;
    }

    int id;

    cout << "\nEnter Book ID: ";
    cin >> id;
    cin.ignore();

    for(int i = 0; i < total; i++)
    {
        if(books[i].id == id)
        {
            cout << "\nBook ID Already Exists!";
            return;
        }
    }

    books[total].id = id;

    cout << "Enter Book Name: ";
    getline(cin, books[total].name);

    cout << "Enter Author Name: ";
    getline(cin, books[total].author);

    books[total].issued = false;
    books[total].issuedTo = "None";

    total++;

    cout << "\nBook Added Successfully!\n";
}

// Display Books
void Library::displayBooks()
{
    if(total == 0)
    {
        cout << "\nNo Books Available!\n";
        return;
    }

    cout << "\n-------------------------------------------------------------------------------";
    cout << "\nID\tBook Name\t\tAuthor\t\tStatus\t\tIssued To";
    cout << "\n-------------------------------------------------------------------------------";

    for(int i = 0; i < total; i++)
    {
        cout << books[i].id << "\t"
             << books[i].name << "\t\t"
             << books[i].author << "\t\t"
             << (books[i].issued ? "Issued" : "Available") << "\t\t"
             << books[i].issuedTo << endl;
    }
}

// Search Book
void Library::searchBook()
{
    int choice;

    cout << "\n1. Search by ID";
    cout << "\n2. Search by Name";
    cout << "\nEnter Choice: ";
    cin >> choice;
    cin.ignore();

    if(choice == 1)
    {
        int id;
        bool found = false;

        cout << "Enter Book ID: ";
        cin >> id;

        for(int i = 0; i < total; i++)
        {
            if(books[i].id == id)
            {
                cout << "\nBook Found";
                cout << "\nID : " << books[i].id;
                cout << "\nName : " << books[i].name;
                cout << "\nAuthor : " << books[i].author;
                cout << "\nStatus : "
                     << (books[i].issued ? "Issued" : "Available");
                cout << "\nIssued To : " << books[i].issuedTo << endl;

                found = true;
                break;
            }
        }

        if(!found)
            cout << "\nBook Not Found!";
    }
    else
    {
        string name;
        bool found = false;

        cout << "Enter Book Name: ";
        getline(cin, name);

        for(int i = 0; i < total; i++)
        {
            if(books[i].name == name)
            {
                cout << "\nBook Found";
                cout << "\nID : " << books[i].id;
                cout << "\nAuthor : " << books[i].author;
                cout << "\nStatus : "
                     << (books[i].issued ? "Issued" : "Available");
                cout << "\nIssued To : " << books[i].issuedTo << endl;

                found = true;
            }
        }

        if(!found)
            cout << "\nBook Not Found!";
    }
}
// Issue Book
void Library::issueBook()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Issue: ";
    cin >> id;
    cin.ignore();

    for(int i = 0; i < total; i++)
    {
        if(books[i].id == id)
        {
            found = true;

            if(books[i].issued)
            {
                cout << "\nBook is already issued to " << books[i].issuedTo;
            }
            else
            {
                books[i].issued = true;

                cout << "Enter Student Name: ";
                getline(cin, books[i].issuedTo);

                cout << "\nBook Issued Successfully!";
            }
            return;
        }
    }

    if(!found)
        cout << "\nBook Not Found!";
}

// Return Book
void Library::returnBook()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Return: ";
    cin >> id;

    for(int i = 0; i < total; i++)
    {
        if(books[i].id == id)
        {
            found = true;

            if(books[i].issued)
            {
                int daysLate;

                cout << "Enter Late Days (0 if on time): ";
                cin >> daysLate;

                if(daysLate > 0)
                {
                    int fine = daysLate * 10;
                    cout << "\nFine = Rs. " << fine;
                }

                books[i].issued = false;
                books[i].issuedTo = "None";

                cout << "\nBook Returned Successfully!";
            }
            else
            {
                cout << "\nBook is already available.";
            }

            return;
        }
    }

    if(!found)
        cout << "\nBook Not Found!";
}

// Update Book
void Library::updateBook()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Update: ";
    cin >> id;
    cin.ignore();

    for(int i = 0; i < total; i++)
    {
        if(books[i].id == id)
        {
            found = true;

            cout << "Enter New Book Name: ";
            getline(cin, books[i].name);

            cout << "Enter New Author Name: ";
            getline(cin, books[i].author);

            cout << "\nBook Updated Successfully!";
            return;
        }
    }

    if(!found)
        cout << "\nBook Not Found!";
}

// Delete Book
void Library::deleteBook()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Delete: ";
    cin >> id;

    for(int i = 0; i < total; i++)
    {
        if(books[i].id == id)
        {
            found = true;

            for(int j = i; j < total - 1; j++)
            {
                books[j] = books[j + 1];
            }

            total--;

            cout << "\nBook Deleted Successfully!";
            return;
        }
    }

    if(!found)
        cout << "\nBook Not Found!";
}

// Menu
void Library::menu()
{
    loadData();

    int choice;

    do
    {
        cout << "\n========================================";
        cout << "\n   LIBRARY MANAGEMENT SYSTEM";
        cout << "\n========================================";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search Book";
        cout << "\n4. Issue Book";
        cout << "\n5. Return Book";
        cout << "\n6. Update Book";
        cout << "\n7. Delete Book";
        cout << "\n8. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            issueBook();
            break;

        case 5:
            returnBook();
            break;

        case 6:
            updateBook();
            break;

        case 7:
            deleteBook();
            break;

        case 8:
            saveData();
            cout << "\nData Saved Successfully!";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while(choice != 8);
}