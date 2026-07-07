#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstdio>

using namespace std;

class Book
{
private:
    int bookId;
    string title;
    string author;
    bool issued;

public:
    void input()
    {
        cout << "Enter Book ID: ";
        cin >> bookId;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        issued = false;
    }

    void display() const
    {
        cout << "\nBook ID : " << bookId;
        cout << "\nTitle   : " << title;
        cout << "\nAuthor  : " << author;
        cout << "\nStatus  : " << (issued ? "Issued" : "Available");
        cout << "\n-----------------------------\n";
    }

    int getBookId() const
    {
        return bookId;
    }

    string getTitle() const
    {
        return title;
    }

    string getAuthor() const
    {
        return author;
    }

    bool isIssued() const
    {
        return issued;
    }

    void issue()
    {
        issued = true;
    }

    void returnBook()
    {
        issued = false;
    }

    void saveToFile(ofstream &file) const
    {
        file << bookId << '\n';
        file << title << '\n';
        file << author << '\n';
        file << issued << '\n';
    }

    bool readFromFile(ifstream &file)
    {
        if (!(file >> bookId))
            return false;

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(file, title);
        getline(file, author);

        if (!(file >> issued))
            return false;

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        return true;
    }
};

bool bookExists(int id)
{
    ifstream file("books.txt");
    Book book;

    while (book.readFromFile(file))
    {
        if (book.getBookId() == id)
            return true;
    }

    return false;
}

void addBook()
{
    Book book;
    book.input();

    if (bookExists(book.getBookId()))
    {
        cout << "\nBook ID already exists.\n";
        return;
    }

    ofstream file("books.txt", ios::app);

    if (!file)
    {
        cout << "\nUnable to open data file.\n";
        return;
    }

    book.saveToFile(file);

    cout << "\nBook added successfully.\n";
}

void displayBooks()
{
    ifstream file("books.txt");

    if (!file)
    {
        cout << "\nNo books available.\n";
        return;
    }

    Book book;
    bool found = false;

    cout << "\n========== LIBRARY BOOKS ==========\n";

    while (book.readFromFile(file))
    {
        book.display();
        found = true;
    }

    if (!found)
        cout << "\nNo books available.\n";
}

void issueBook()
{
    int id;

    cout << "Enter Book ID to Issue: ";
    cin >> id;

    ifstream inputFile("books.txt");

    if (!inputFile)
    {
        cout << "\nNo books available.\n";
        return;
    }

    ofstream tempFile("temp.txt");

    Book book;
    bool found = false;
    bool successful = false;

    while (book.readFromFile(inputFile))
    {
        if (book.getBookId() == id)
        {
            found = true;

            if (!book.isIssued())
            {
                book.issue();
                successful = true;
            }
        }

        book.saveToFile(tempFile);
    }

    inputFile.close();
    tempFile.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found)
        cout << "\nBook not found.\n";
    else if (!successful)
        cout << "\nBook is already issued.\n";
    else
        cout << "\nBook issued successfully.\n";
}

void returnBook()
{
    int id;

    cout << "Enter Book ID to Return: ";
    cin >> id;

    ifstream inputFile("books.txt");

    if (!inputFile)
    {
        cout << "\nNo books available.\n";
        return;
    }

    ofstream tempFile("temp.txt");

    Book book;
    bool found = false;
    bool successful = false;

    while (book.readFromFile(inputFile))
    {
        if (book.getBookId() == id)
        {
            found = true;

            if (book.isIssued())
            {
                book.returnBook();
                successful = true;
            }
        }

        book.saveToFile(tempFile);
    }

    inputFile.close();
    tempFile.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found)
        cout << "\nBook not found.\n";
    else if (!successful)
        cout << "\nBook is not currently issued.\n";
    else
        cout << "\nBook returned successfully.\n";
}

void searchBook()
{
    string keyword;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Book Title or Author: ";
    getline(cin, keyword);

    ifstream file("books.txt");

    if (!file)
    {
        cout << "\nNo books available.\n";
        return;
    }

    Book book;
    bool found = false;

    while (book.readFromFile(file))
    {
        if (book.getTitle().find(keyword) != string::npos ||
            book.getAuthor().find(keyword) != string::npos)
        {
            book.display();
            found = true;
        }
    }

    if (!found)
        cout << "\nNo matching books found.\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "       LIBRARY MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";

        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search Book by Title or Author\n";
        cout << "6. Exit\n";

        cout << "=====================================\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                issueBook();
                break;

            case 4:
                returnBook();
                break;

            case 5:
                searchBook();
                break;

            case 6:
                cout << "\nExiting Library Management System...\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}