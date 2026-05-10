#include "Doctor.h"

Doctor::Doctor() : fee(0.0f) {
    specialization[0] = '\0';
    contact[0] = '\0';
}

void Doctor::setData(int did, const char* n, const char* spec,
                     const char* c, const char* pass, float f) {
    id = did;
    strCopy(name, n, 99);
    strCopy(specialization, spec, 59);
    strCopy(contact, c, 14);
    strCopy(password, pass, 99);
    fee = f;
}

const char* Doctor::getSpecialization() const {
    return specialization;
}

const char* Doctor::getContact() const {
    return contact;
}

float Doctor::getFee() const {
    return fee;
}

bool Doctor::operator==(const Doctor& other) const {
    return id == other.id;
}

bool Doctor::operator==(int did) const {
    return id == did;
}

ostream& operator<<(ostream& out, const Doctor& d) {
    out << d.id << " | "
        << d.name << " | "
        << d.specialization << " | "
        << d.contact << " | "
        << "PKR " << d.fee;
    return out;
}

void Doctor::display() const {
    cout << *this << endl;
}

void Doctor::menu() {
}