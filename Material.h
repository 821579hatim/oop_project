#ifndef MATERIAL_H
#define MATERIAL_H

#include <iostream>
#include <string>

using namespace std;

// Requirement: Objects and Classes
class Material {
protected:
    string title;
    string author;
    bool isBorrowed;

public:
    // Requirement: Constructors
    Material(string t, string a) : title(t), author(a), isBorrowed(false) {}

    // Requirement: Destructors (Virtual)
    virtual ~Material() {}

    string getTitle() const { return title; }
    bool getStatus() const { return isBorrowed; }

    void borrowItem() { isBorrowed = true; }
    void returnItem() { isBorrowed = false; }
    void setBorrowed(bool status) { isBorrowed = status; }

    // Requirement: Polymorphism and virtual functions (Pure virtual)
    virtual void showDetails() const = 0;
    
    // Requirement: Files (Helper for file I/O)
    virtual string formatForFile() const = 0;
};

#endif
