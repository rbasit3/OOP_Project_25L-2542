#ifndef PERSON_H
#define PERSON_H

#include <iostream>
using namespace std;
// Abstract base class for all user types
class Person {
protected:
    int    id;
    char   name[100];
    char   password[100];

    //manual char-array copy
    void strCopy(char* dest, const char* src, int maxLen = 99) const {
        int i = 0;
        while (src[i] != '\0' && i < maxLen) {
            dest[i] = src[i];
            i++;
        }
        dest[i] = '\0';
    }

    //manual char-array compare
    bool strEqual(const char* a, const char* b) const {
        int i = 0;
        while (a[i] != '\0' && b[i] != '\0') {
            if (a[i] != b[i]) return false;
            i++;
        }
        return a[i] == '\0' && b[i] == '\0';
    }

public:
    Person() : id(0) {
        name[0]     = '\0';
        password[0] = '\0';
    }

    virtual ~Person() {}
    virtual void display() const = 0;
    virtual void menu()          = 0;
    int         getID()       const { return id; }
    const char* getName()     const { return name; }
    const char* getPassword() const { return password; }
    void setID(int i)               { id = i; }
    void setName(const char* n)     { strCopy(name, n, 99); }
    void setPassword(const char* p) { strCopy(password, p, 99); }

    bool checkPassword(const char* p) const { return strEqual(password, p); }
};

#endif