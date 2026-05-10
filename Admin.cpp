#include "Admin.h"

Admin::Admin() {
}

void Admin::setData(int aid, const char* n, const char* pass) {
    id = aid;
    strCopy(name, n, 99);
    strCopy(password, pass, 99);
}

void Admin::display() const {
    cout << id << " | " << name << endl;
}

void Admin::menu() {
}