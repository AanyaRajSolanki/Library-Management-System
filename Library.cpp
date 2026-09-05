#include "Library.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

// Constructor
Library::Library()
{
    totalBooks = 0;
    totalMembers = 0;
}

// ================= FILE HANDLING =================

// Load Data
void Library::loadData()
{
    totalBooks = 0;
    totalMembers = 0;

    // Load books
    ifstream bookFile("books.txt");

    if(bookFile)
    {
        while(totalBooks < 100 && bookFile.peek() != EOF)
        {
            books[totalBooks].readFromFile(bookFile);

            if(bookFile)
                totalBooks++;
        }

        bookFile.close();
    }

    // Load members
    ifstream memberFile("members.txt");

    if(memberFile)
    {
        while(totalMembers < 100 && memberFile.peek() != EOF)
        {
            members[totalMembers].readFromFile(memberFile);

            if(memberFile)
                totalMembers++;
        }

        memberFile.close();
    }
}

// Save Data
void Library::saveData()
{
    // Save books
    ofstream bookFile("books.txt");

    for(int i = 0; i < totalBooks; i++)
    {
        books[i].saveToFile(bookFile);
    }

    bookFile.close();

    // Save members
    ofstream memberFile("members.txt");

    for(int i = 0; i < totalMembers; i++)
    {
        members[i].saveToFile(memberFile);
    }

    memberFile.close();
}

// ================= BOOK MANAGEMENT =================

// Add Book
void Library::addBook()
{
    if(totalBooks >= 100)
    {
        cout << "\nLibrary is Full!";
        return;
    }

    int id;

    cout << "\nEnter Book ID: ";

    if(!(cin >> id))
    {
        cout << "\nInvalid ID!";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Check duplicate ID
    for(int i = 0; i < totalBooks; i++)
    {
        if(books[i].id == id)
        {
            cout << "\nBook ID Already Exists!";
            return;
        }
    }

    books[totalBooks].id = id;

    cout << "Enter Book Title: ";
    getline(cin, books[totalBooks].name);

    cout << "Enter Author Name: ";
    getline(cin, books[totalBooks].author);

    cout << "Enter Category: ";
    getline(cin, books[totalBooks].category);

    books[totalBooks].issued = false;
    books[totalBooks].issuedTo = "None";

    totalBooks++;

    cout << "\nBook Added Successfully!\n";
}

// Display Books
void Library::displayBooks()
{
    if(totalBooks == 0)
    {
        cout << "\nNo Books Available!\n";
        return;
    }

    cout << "\n==========================================================================";
    cout << "\nID\tTitle\t\tAuthor\t\tCategory\tStatus";
    cout << "\n==========================================================================";

    for(int i = 0; i < totalBooks; i++)
    {
        cout << "\n" << books[i].id
             << "\t" << books[i].name
             << "\t\t" << books[i].author
             << "\t\t" << books[i].category
             << "\t\t" << (books[i].issued ? "Issued" : "Available");

        if(books[i].issued)
        {
            cout << "\n\t\tIssued To: " << books[i].issuedTo;
        }

        cout << "\n";
    }

    cout << "==========================================================================\n";
}

// Search Book
void Library::searchBook()
{
    if(totalBooks == 0)
    {
        cout << "\nNo Books Available!\n";
        return;
    }

    int choice;

    cout << "\n----------- SEARCH BOOK -----------";
    cout << "\n1. Search by Book ID";
    cout << "\n2. Search by Title";
    cout << "\n3. Search by Author";
    cout << "\n4. Search by Category";
    cout << "\nEnter Choice: ";

    if(!(cin >> choice))
    {
        cout << "\nInvalid Choice!";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if(choice == 1)
    {
        int id;
        bool found = false;

        cout << "Enter Book ID: ";
        cin >> id;

        for(int i = 0; i < totalBooks; i++)
        {
            if(books[i].id == id)
            {
                cout << "\nBook Found!";
                cout << "\nID       : " << books[i].id;
                cout << "\nTitle    : " << books[i].name;
                cout << "\nAuthor   : " << books[i].author;
                cout << "\nCategory : " << books[i].category;
                cout << "\nStatus   : "
                     << (books[i].issued ? "Issued" : "Available");
                cout << "\nIssued To: " << books[i].issuedTo << endl;

                found = true;
                break;
            }
        }

        if(!found)
            cout << "\nBook Not Found!";
    }

    else if(choice == 2 || choice == 3 || choice == 4)
    {
        string searchValue;
        bool found = false;

        if(choice == 2)
            cout << "Enter Book Title: ";
        else if(choice == 3)
            cout << "Enter Author Name: ";
        else
            cout << "Enter Category: ";

        getline(cin, searchValue);

        for(int i = 0; i < totalBooks; i++)
        {
            bool match = false;

            if(choice == 2 && books[i].name == searchValue)
                match = true;

            if(choice == 3 && books[i].author == searchValue)
                match = true;

            if(choice == 4 && books[i].category == searchValue)
                match = true;

            if(match)
            {
                cout << "\nBook Found!";
                cout << "\nID       : " << books[i].id;
                cout << "\nTitle    : " << books[i].name;
                cout << "\nAuthor   : " << books[i].author;
                cout << "\nCategory : " << books[i].category;
                cout << "\nStatus   : "
                     << (books[i].issued ? "Issued" : "Available");
                cout << "\nIssued To: " << books[i].issuedTo << "\n";

                found = true;
            }
        }

        if(!found)
            cout << "\nBook Not Found!";
    }

    else
    {
        cout << "\nInvalid Search Choice!";
    }
}

// Issue Book
void Library::issueBook()
{
    int bookID;
    int memberID;

    cout << "\nEnter Book ID to Issue: ";

    if(!(cin >> bookID))
    {
        cout << "\nInvalid Book ID!";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // Find book
    int bookIndex = -1;

    for(int i = 0; i < totalBooks; i++)
    {
        if(books[i].id == bookID)
        {
            bookIndex = i;
            break;
        }
    }

    if(bookIndex == -1)
    {
        cout << "\nBook Not Found!";
        return;
    }

    // Check availability
    if(books[bookIndex].issued)
    {
        cout << "\nBook is currently unavailable.";
        cout << "\nAlready issued to: " << books[bookIndex].issuedTo;
        return;
    }

    cout << "Enter Member ID: ";

    if(!(cin >> memberID))
    {
        cout << "\nInvalid Member ID!";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // Find member
    int memberIndex = -1;

    for(int i = 0; i < totalMembers; i++)
    {
        if(members[i].id == memberID)
        {
            memberIndex = i;
            break;
        }
    }

    if(memberIndex == -1)
    {
        cout << "\nMember Not Found!";
        return;
    }

    // Issue book
    books[bookIndex].issued = true;
    books[bookIndex].issuedTo = members[memberIndex].name;

    cout << "\nBook Issued Successfully!";
    cout << "\nBook: " << books[bookIndex].name;
    cout << "\nMember: " << members[memberIndex].name << "\n";
}

// Return Book
void Library::returnBook()
{
    int id;

    cout << "\nEnter Book ID to Return: ";

    if(!(cin >> id))
    {
        cout << "\nInvalid Book ID!";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for(int i = 0; i < totalBooks; i++)
    {
        if(books[i].id == id)
        {
            if(books[i].issued)
            {
                books[i].issued = false;
                books[i].issuedTo = "None";

                cout << "\nBook Returned Successfully!";
                cout << "\nStatus: Available\n";
            }
            else
            {
                cout << "\nBook is already available.";
            }

            return;
        }
    }

    cout << "\nBook Not Found!";
}

// Update Book
void Library::updateBook()
{
    int id;

    cout << "\nEnter Book ID to Update: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for(int i = 0; i < totalBooks; i++)
    {
        if(books[i].id == id)
        {
            cout << "Enter New Book Title: ";
            getline(cin, books[i].name);

            cout << "Enter New Author Name: ";
            getline(cin, books[i].author);

            cout << "Enter New Category: ";
            getline(cin, books[i].category);

            cout << "\nBook Updated Successfully!";
            return;
        }
    }

    cout << "\nBook Not Found!";
}

// Delete Book
void Library::deleteBook()
{
    int id;

    cout << "\nEnter Book ID to Delete: ";
    cin >> id;

    for(int i = 0; i < totalBooks; i++)
    {
        if(books[i].id == id)
        {
            if(books[i].issued)
            {
                cout << "\nCannot delete an issued book!";
                return;
            }

            for(int j = i; j < totalBooks - 1; j++)
            {
                books[j] = books[j + 1];
            }

            totalBooks--;

            cout << "\nBook Deleted Successfully!";
            return;
        }
    }

    cout << "\nBook Not Found!";
}

// ================= MEMBER MANAGEMENT =================

// Add Member
void Library::addMember()
{
    if(totalMembers >= 100)
    {
        cout << "\nMember Limit Reached!";
        return;
    }

    int id;

    cout << "\nEnter Member ID: ";

    if(!(cin >> id))
    {
        cout << "\nInvalid Member ID!";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Check duplicate ID
    for(int i = 0; i < totalMembers; i++)
    {
        if(members[i].id == id)
        {
            cout << "\nMember ID Already Exists!";
            return;
        }
    }

    members[totalMembers].id = id;

    cout << "Enter Member Name: ";
    getline(cin, members[totalMembers].name);

    cout << "Enter Email: ";
    getline(cin, members[totalMembers].email);

    cout << "Enter Phone Number: ";
    getline(cin, members[totalMembers].phone);

    totalMembers++;

    cout << "\nMember Added Successfully!\n";
}

// Display Members
void Library::displayMembers()
{
    if(totalMembers == 0)
    {
        cout << "\nNo Members Available!\n";
        return;
    }

    cout << "\n==============================================================";
    cout << "\nID\tName\t\tEmail\t\tPhone";
    cout << "\n==============================================================";

    for(int i = 0; i < totalMembers; i++)
    {
        cout << "\n" << members[i].id
             << "\t" << members[i].name
             << "\t\t" << members[i].email
             << "\t\t" << members[i].phone;
    }

    cout << "\n==============================================================\n";
}

// Search Member
void Library::searchMember()
{
    if(totalMembers == 0)
    {
        cout << "\nNo Members Available!";
        return;
    }

    int id;

    cout << "\nEnter Member ID to Search: ";

    if(!(cin >> id))
    {
        cout << "\nInvalid Member ID!";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for(int i = 0; i < totalMembers; i++)
    {
        if(members[i].id == id)
        {
            cout << "\nMember Found!";
            cout << "\nID    : " << members[i].id;
            cout << "\nName  : " << members[i].name;
            cout << "\nEmail : " << members[i].email;
            cout << "\nPhone : " << members[i].phone << "\n";

            return;
        }
    }

    cout << "\nMember Not Found!";
}

// ================= STATISTICS =================

void Library::showStatistics()
{
    int availableBooks = 0;
    int issuedBooks = 0;

    for(int i = 0; i < totalBooks; i++)
    {
        if(books[i].issued)
            issuedBooks++;
        else
            availableBooks++;
    }

    cout << "\n================================";
    cout << "\n       LIBRARY STATISTICS";
    cout << "\n================================";
    cout << "\nTotal Books     : " << totalBooks;
    cout << "\nAvailable Books : " << availableBooks;
    cout << "\nIssued Books    : " << issuedBooks;
    cout << "\nTotal Members   : " << totalMembers;
    cout << "\n================================\n";
}

// ================= MENU =================

void Library::menu()
{
    loadData();

    int choice;

    do
    {
        cout << "\n========================================";
        cout << "\n       LIBRARY MANAGEMENT SYSTEM";
        cout << "\n========================================";

        cout << "\n1. Add Book";
        cout << "\n2. View Books";
        cout << "\n3. Search Book";
        cout << "\n4. Add Member";
        cout << "\n5. View Members";
        cout << "\n6. Issue Book";
        cout << "\n7. Return Book";
        cout << "\n8. Library Statistics";
        cout << "\n9. Save Data";
        cout << "\n10. Exit";

        cout << "\nEnter Your Choice: ";

        if(!(cin >> choice))
        {
            cout << "\nInvalid Input! Please enter a number.";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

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
            addMember();
            break;

        case 5:
            displayMembers();
            break;

        case 6:
            issueBook();
            break;

        case 7:
            returnBook();
            break;

        case 8:
            showStatistics();
            break;

        case 9:
            saveData();
            cout << "\nData Saved Successfully!";
            break;

        case 10:
            saveData();
            cout << "\nData Saved Successfully!";
            cout << "\nThank You for using Library Management System!";
            break;

        default:
            cout << "\nInvalid Choice! Please choose 1-10.";
        }

    } while(choice != 10);
}