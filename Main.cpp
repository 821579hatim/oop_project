#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
#include "Book.h"
#include "Magazine.h"

using namespace std;

const string DB_FILE = "library_data.txt";

// --- FEATURE 4: CONSOLE COLORS (Works natively on macOS) ---
const string RESET   = "\033[0m";
const string RED     = "\033[31m";
const string GREEN   = "\033[32m";
const string YELLOW  = "\033[33m";
const string BLUE    = "\033[34m";
const string CYAN    = "\033[36m";
const string BOLD    = "\033[1m";

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Requirement: Functions with overloading (Version 1 - Info)
void printMessage(string msg) {
    cout << GREEN << "--- Info: " << msg << " ---" << RESET << endl;
}

// Requirement: Functions with overloading (Version 2 - Error)
void printMessage(string msg, int errorCode) {
    cout << RED << "--- Error (" << errorCode << "): " << msg << " ---" << RESET << endl;
}

// Requirement: Other functionalities (Files - Save)
void saveData(const vector<Material*>& lib) {
    ofstream file(DB_FILE);
    if (file.is_open()) {
        for (Material* m : lib) {
            file << m->formatForFile() << endl;
        }
        file.close();
        printMessage("Data saved successfully");
    } else {
        printMessage("Could not save file", 500);
    }
}

// Requirement: Other functionalities (Files - Load)
void loadData(vector<Material*>& lib) {
    ifstream file(DB_FILE);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string segment;
        vector<string> parts; // Variable declared as 'parts'

        // Fixed: changed 'partes' to 'parts' below
        while (getline(ss, segment, '|')) {
            parts.push_back(segment);
        }

        if (parts.size() >= 5) {
            string type = parts[0];
            string title = parts[1];
            string author = parts[2];
            int extra = stoi(parts[3]);
            bool status = (parts[4] == "1");

            Material* newItem = nullptr;
            
            // Requirement: Conditions
            if (type == "B") {
                newItem = new Book(title, author, extra);
            } else if (type == "M") {
                newItem = new Magazine(title, author, extra);
            }

            if (newItem != nullptr) {
                newItem->setBorrowed(status);
                lib.push_back(newItem);
            }
        }
    }
    file.close();
}

int main() {
    // Requirement: Dynamic allocation
    vector<Material*> library;
    
    loadData(library);

    int option = 0;

    // Requirement: Loops
    while (option != 7) {
        // UI with Colors
        cout << "\n" << BOLD << CYAN << "=== LIBRARY SYSTEM ===" << RESET << endl;
        cout << "1. Add " << YELLOW << "Book" << RESET << endl;
        cout << "2. Add " << YELLOW << "Magazine" << RESET << endl;
        cout << "3. Show Catalog" << endl;
        cout << "4. Borrow/Return Item" << endl;
        cout << "5. Save Data" << endl;
        cout << "6. " << BOLD << "Search Item" << RESET << endl; // Feature 3
        cout << "7. Exit" << endl;
        cout << "Select: ";
        cin >> option;

        if (cin.fail()) {
            printMessage("Invalid input", 101);
            clearInputBuffer();
            option = 0;
            continue;
        }

        string t, a;
        int e;

        // Requirement: Conditions (Switch)
        switch (option) {
            case 1:
                cout << "Title: "; cin >> t;
                cout << "Author: "; cin >> a;
                cout << "Pages: "; cin >> e;
                library.push_back(new Book(t, a, e)); // Requirement: 'new' operator
                printMessage("Book added");
                break;

            case 2:
                cout << "Title: "; cin >> t;
                cout << "Editor: "; cin >> a;
                cout << "Issue Number: "; cin >> e;
                library.push_back(new Magazine(t, a, e));
                printMessage("Magazine added");
                break;

            case 3:
                cout << "\n" << BLUE << "--- CATALOG ---" << RESET << endl;
                if (library.empty()) cout << "(Empty)" << endl;
                for (size_t i = 0; i < library.size(); i++) {
                    // Requirement: Access via pointer "->"
                    cout << BOLD << i << ". " << RESET;
                    library[i]->showDetails();
                }
                break;

            case 4:
                int id;
                cout << "Enter Item ID: "; cin >> id;
                if (id >= 0 && id < (int)library.size()) {
                    if (library[id]->getStatus()) {
                        library[id]->returnItem();
                        printMessage("Item returned");
                    } else {
                        library[id]->borrowItem();
                        printMessage("Item borrowed");
                    }
                } else {
                    printMessage("Invalid ID", 404);
                }
                break;

            case 5:
                saveData(library);
                break;

            // --- FEATURE 3: SEARCH FUNCTIONALITY ---
            case 6: {
                string query;
                cout << "Search (enter a keyword): ";
                cin >> query;
                bool found = false;
                cout << "\n" << BLUE << "--- SEARCH RESULTS ---" << RESET << endl;
                
                for (size_t i = 0; i < library.size(); i++) {
                    // Simple substring search in Title
                    bool matchTitle = library[i]->getTitle().find(query) != string::npos;
                    
                    if (matchTitle) {
                        cout << BOLD << i << ". " << RESET;
                        library[i]->showDetails();
                        found = true;
                    }
                }
                
                if (!found) cout << RED << "No items found matching '" << query << "'" << RESET << endl;
                break;
            }

            case 7:
                saveData(library);
                // Requirement: Memory Management (Delete)
                for (Material* m : library) {
                    delete m;
                }
                library.clear();
                cout << BOLD << "Goodbye!" << RESET << endl;
                break;

            default:
                printMessage("Unknown option", 0);
        }
    }

    return 0;
}
