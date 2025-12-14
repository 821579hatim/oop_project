#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "Material.h"

// Requirement: Inheritance
class Magazine : public Material {
private:
    int issueNumber;

public:
    Magazine(string t, string a, int n) : Material(t, a), issueNumber(n) {}

    // Requirement: Polymorphism (Override)
    void showDetails() const override {
        cout << "[MAGAZINE] Title: " << title 
             << " | Editor: " << author 
             << " | Issue No: " << issueNumber 
             << " | Status: " << (isBorrowed ? "BORROWED" : "AVAILABLE") << endl;
    }

    string formatForFile() const override {
        return "M|" + title + "|" + author + "|" + to_string(issueNumber) + "|" + (isBorrowed ? "1" : "0");
    }
};

#endif
