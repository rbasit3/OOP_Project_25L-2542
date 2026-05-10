#ifndef ADMIN_H
#define ADMIN_H

#include "Person.h"
#include <iostream>
using namespace std;

// Represents the system administrator
class Admin : public Person {
public:
    Admin();

    void setData(int aid, const char* n, const char* pass);

    void display() const override;
    void menu() override;
};

#endif