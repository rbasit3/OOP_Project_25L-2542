#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"
#include <iostream>
using namespace std;

// Represents a registered patient
class Patient : public Person {
private:
    int age;
    char gender[5];    // M or F
    char contact[15];
    float balance;

public:
    Patient();

    void setData(int pid, const char* n, int a, const char* g,
                 const char* c, const char* pass, float bal);

    int getAge() const;
    const char* getGender() const;
    const char* getContact() const;
    float getBalance() const;

    // Operator Overloading
    Patient& operator+=(float amount);
    Patient& operator-=(float amount);
    bool operator==(const Patient& other) const;
    bool operator==(int pid) const;

    // cout overloading
    friend ostream& operator<<(ostream& out, const Patient& p);

    void display() const override;
    void menu() override;
};

#endif