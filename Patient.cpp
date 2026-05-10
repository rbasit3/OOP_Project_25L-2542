#include "Patient.h"

Patient::Patient() : age(0), balance(0.0f) {
    gender[0] = '\0';
    contact[0] = '\0';
}

void Patient::setData(int pid, const char* n, int a, const char* g,
                      const char* c, const char* pass, float bal) {
    id = pid;
    strCopy(name, n, 99);
    age = a;
    strCopy(gender, g, 4);
    strCopy(contact, c, 14);
    strCopy(password, pass, 99);
    balance = bal;
}

int Patient::getAge() const {
    return age;
}

const char* Patient::getGender() const {
    return gender;
}

const char* Patient::getContact() const {
    return contact;
}

float Patient::getBalance() const {
    return balance;
}

Patient& Patient::operator+=(float amount) {
    balance += amount;
    return *this;
}

Patient& Patient::operator-=(float amount) {
    balance -= amount;
    return *this;
}

bool Patient::operator==(const Patient& other) const {
    return id == other.id;
}

bool Patient::operator==(int pid) const {
    return id == pid;
}

ostream& operator<<(ostream& out, const Patient& p) {
    out << p.id << " | "
        << p.name << " | "
        << p.age << " | "
        << p.gender << " | "
        << p.contact << " | "
        << "PKR " << p.balance;
    return out;
}

void Patient::display() const {
    cout << *this << endl;
}

void Patient::menu() {
    // implemented in main logic
}