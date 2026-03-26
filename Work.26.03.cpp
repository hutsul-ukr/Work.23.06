#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;

#define MAX_TITLE 100
#define MAX_BOOKS 1000

struct Book {
    char title[MAX_TITLE];
    char author[MAX_TITLE];
    int year;
};

Book library[MAX_BOOKS];
int bookCount = 0;

// Add a book
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        cout << "Library is full!\n";
        return;
    }
    cout << "Enter title: ";
    cin.ignore();
    cin.getline(library[bookCount].title, MAX_TITLE);
    cout << "Enter author: ";
    cin.getline(library[bookCount].author, MAX_TITLE);
    cout << "Enter year: ";
    cin >> library[bookCount].year;
    bookCount++;
}

// Delete a book by index
void deleteBook() {
    int index;
    cout << "Enter index of book to delete (0.." << bookCount - 1 << "): ";
    cin >> index;
    if (index < 0 || index >= bookCount) {
        cout << "Invalid index!\n";
        return;
    }
    for (int i = index; i < bookCount - 1; i++) {
        library[i] = library[i + 1];
    }
    bookCount--;
}

// Search for a book
void searchBook() {
    int choice;
    cout << "Search by: 1. Title  2. Year\n";
    cin >> choice;
    if (choice == 1) {
        char query[MAX_TITLE];
        cout << "Enter title: ";
        cin.ignore();
        cin.getline(query, MAX_TITLE);
        for (int i = 0; i < bookCount; i++) {
            if (strcmp(library[i].title, query) == 0) {
                cout << i << ": " << library[i].title << " - " << library[i].author << " (" << library[i].year << ")\n";
            }
        }
    }
    else {
        int y;
        cout << "Enter year: ";
        cin >> y;
        for (int i = 0; i < bookCount; i++) {
            if (library[i].year == y) {
                cout << i << ": " << library[i].title << " - " << library[i].author << " (" << library[i].year << ")\n";
            }
        }
    }
}

// Show all books
void showBooks() {
    for (int i = 0; i < bookCount; i++) {
        cout << i << ": " << library[i].title << " - " << library[i].author << " (" << library[i].year << ")\n";
    }
}

// Sort books
void sortBooks() {
    int choice;
    cout << "Sort by: 1. Title  2. Year\n";
    cin >> choice;
    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = i + 1; j < bookCount; j++) {
            if ((choice == 1 && strcmp(library[i].title, library[j].title) > 0) ||
                (choice == 2 && library[i].year > library[j].year)) {
                Book tmp = library[i];
                library[i] = library[j];
                library[j] = tmp;
            }
        }
    }
}

// Save to file
void saveToFile() {
    FILE* f = fopen("library.dat", "wb");
    if (!f) { cout << "Error opening file!\n"; return; }
    fwrite(&bookCount, sizeof(int), 1, f);
    fwrite(library, sizeof(Book), bookCount, f);
    fclose(f);
    cout << "Saved!\n";
}

// Load from file
void loadFromFile() {
    FILE* f = fopen("library.dat", "rb");
    if (!f) { cout << "File not found!\n"; return; }
    fread(&bookCount, sizeof(int), 1, f);
    fread(library, sizeof(Book), bookCount, f);
    fclose(f);
    cout << "Loaded!\n";
}

// Main menu
int main() {
    int choice;
    do {
        cout << "\nLibrary:\n";
        cout << "1. Add book\n";
        cout << "2. Delete book\n";
        cout << "3. Search book\n";
        cout << "4. Show all books\n";
        cout << "5. Sort books\n";
        cout << "6. Save to file\n";
        cout << "7. Load from file\n";
        cout << "0. Exit\n";
        cout << "Choose action: ";
        cin >> choice;
        switch (choice) {
        case 1: addBook(); break;
        case 2: deleteBook(); break;
        case 3: searchBook(); break;
        case 4: showBooks(); break;
        case 5: sortBooks(); break;
        case 6: saveToFile(); break;
        case 7: loadFromFile(); break;
        case 0: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
    return 0;
}