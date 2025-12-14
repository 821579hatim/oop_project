#ifndef BOOK_H
#define BOOK_H

#include "Material.h"

// Requirement: Inheritance
class Book : public Material {
private:
    int pageCount;

public:
    Book(string t, string a, int p) : Material(t, a), pageCount(p) {}

    // Requirement: Polymorphism (Override)
    void showDetails() const override {
        cout << "[BOOK] Title: " << title 
             << " | Author: " << author 
             << " | Pages: " << pageCount 
             << " | Status: " << (isBorrowed ? "BORROWED" : "AVAILABLE") << endl;
    }

    string formatForFile() const override {
        return "B|" + title + "|" + author + "|" + to_string(pageCount) + "|" + (isBorrowed ? "1" : "0");
    }
};

#endif
