#ifndef DOCTOR_H
#define DOCTOR_H

#include "Person.h"
#include <iostream>
using namespace std;

// Represents a hospital doctor with specialization and fee
class Doctor : public Person {
private:
    char specialization[60];
    char contact[15];
    float fee;

public:
    Doctor();

    void setData(int did, const char* n, const char* spec,
                 const char* c, const char* pass, float f);

    const char* getSpecialization() const;
    const char* getContact() const;
    float getFee() const;

    // Operator Overloading
    bool operator==(const Doctor& other) const;
    bool operator==(int did) const;

    void display() const override;
    void menu() override;

    friend ostream& operator<<(ostream& out, const Doctor& d);
};

#endif